#include "vendor/httplib.h"
#include "vendor/json.hpp"
#include "academic.h"
#include <fstream>
#include <iostream>
using namespace std;
using json = nlohmann::json;
using httplib::Request;
using httplib::Response;

const string fileName = "students.json";
json records = json::array();
mutex recordMutex;

void reply(Response& res, int code, const json& data) {
    res.status = code;
    res.set_content(data.dump(), "application/json");
}

string field(const json& data, string key) {
    if (!data.at(key).is_string()) throw invalid_argument("Enter " + key + ".");
    string s = data.at(key);
    auto start = s.find_first_not_of(" ");
    if (start == string::npos || s.size() > 160 || s.find_first_of("\r\n\t") != string::npos)
        throw invalid_argument("Check " + key + " (1 to 160 characters).");
    return s.substr(start, s.find_last_not_of(" ") - start + 1);
}

double score(const json& n) {
    if (!n.is_number() || n < 0 || n > 100)
        throw invalid_argument("Marks and attendance must be numbers from 0 to 100.");
    return n.get<double>();
}

json student(const json& input) {
    double marks[5];
    auto values = input.at("marks");
    if (!values.is_array() || values.size() != 5) throw invalid_argument("Enter five marks.");
    for (int j = 0; j < 5; j++) marks[j] = score(values[j]);
    double a = score(input.at("attendance"));
    Result r = calculate(marks, a);
    return {{"name",field(input,"name")},{"roll",field(input,"roll")},{"marks",values},
        {"attendance",a},{"total",r.total},{"average",r.average},{"percentage",r.percentage},
        {"grade",string(1,r.grade)},{"risk",r.risk},{"status",r.status},{"shortage",r.shortage}};
}

json overview() {
    int n = records.size(), failed = 0, warnings = 0;
    double sum = 0, attendance = 0;
    json grades = {{"A",0},{"B",0},{"C",0},{"D",0},{"F",0}};
    json risks = {{"High",0},{"Medium",0},{"Low",0}};
    for (const auto& s : records) {
        sum += s["percentage"].get<double>();
        attendance += s["attendance"].get<double>();
        failed += s["status"] == "Fail";
        warnings += s["shortage"] > 0;
        grades[s["grade"].get<string>()].get_ref<int64_t&>()++;
        risks[s["risk"].get<string>()].get_ref<int64_t&>()++;
    }
    return {{"count",n},{"average",n ? sum/n : 0},{"passRate",n ? 100.0*(n-failed)/n : 0},
        {"failed",failed},{"attendance",n ? attendance/n : 0},{"warnings",warnings},
        {"grades",grades},{"risks",risks}};
}

bool save(const json& next) {
    ofstream out(fileName + ".tmp", ios::binary);
    out << next.dump(2);
    out.close();
    return out.good() && MoveFileExA((fileName+".tmp").c_str(),fileName.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
}

void change(const Request& req, Response& res) {
    lock_guard<mutex> lock(recordMutex);
    json next = records;
    int i = 0;
    if (req.method != "POST") {
        for (; i < int(next.size()); i++)
            if (to_string(next[i]["id"].get<int>()) == req.matches[1].str()) break;
        if (i == int(next.size())) return reply(res,404,{{"error","Student no longer exists."}});
    }
    if (req.method == "DELETE") next.erase(i);
    else {
        json s;
        try { s = student(json::parse(req.body)); }
        catch (const invalid_argument& e) { return reply(res,400,{{"error",e.what()}}); }
        catch (const json::exception&) { return reply(res,400,{{"error","Incomplete or invalid student data."}}); }
        bool adding = req.method == "POST";
        for (int j = 0; j < int(next.size()); j++)
            if ((adding || j != i) && next[j]["roll"] == s["roll"])
                return reply(res,409,{{"error","Roll number already exists."}});
        if (adding) {
            if (next.size() >= 100) return reply(res,409,{{"error","Class capacity is 100."}});
            s["id"] = next.empty() ? 1 : next.back()["id"].get<int>() + 1;
            next.push_back(s);
        } else {
            s["id"] = next[i]["id"];
            next[i] = s;
        }
    }
    if (!save(next)) return reply(res,500,{{"error","Unable to save students.json."}});
    records = next;
    reply(res,req.method == "POST" ? 201 : 200,{{"ok",true}});
}

int main(int argc, char** argv) {
    int port = argc > 1 ? stoi(argv[1]) : 8787;
    try {
        ifstream in(fileName);
        if (in) {
            json rows = json::parse(in);
            if (!rows.is_array()) throw runtime_error("Expected a record list");
            for (const auto& row : rows) {
                json s = student(row);
                s["id"] = row.at("id").get<int>();
                records.push_back(s);
            }
        } else if (!save(records)) throw runtime_error("Cannot initialize storage");
    } catch (const exception& e) { cerr << "Storage error: " << e.what(); return 1; }
    httplib::Server app;
    app.new_task_queue = [] { return new httplib::ThreadPool(8); };
    app.set_keep_alive_max_count(1);
    app.set_payload_max_length(8192);
    string host = "127.0.0.1:" + to_string(port);
    app.set_pre_routing_handler([host](const Request& req, Response& res) {
        if (req.get_header_value("Host") != host ||
            (req.has_header("Origin") && req.get_header_value("Origin") != "http://" + host) ||
            (req.method != "GET" && req.get_header_value("X-Academic-Client") != "dashboard")) {
            reply(res,403,{{"error","Use the local dashboard."}});
            return httplib::Server::HandlerResponse::Handled;
        }
        res.set_header("Cache-Control","no-store");
        return httplib::Server::HandlerResponse::Unhandled;
    });
    for (string path : {"index.html","style.css","app.js","assets/flowchart.png"}) {
        app.Get(path == "index.html" ? "/" : "/" + path,[path](const Request&,Response& res) {
            res.set_file_content(path);
        });
    }
    app.Get("/api/students",[](const Request&,Response& res) {
        lock_guard<mutex> lock(recordMutex);
        reply(res,200,{{"students",records},{"summary",overview()}});
    });
    app.Post("/api/students",change);
    app.Put(R"(/api/students/(\d+))",change);
    app.Delete(R"(/api/students/(\d+))",change);
    return app.listen("127.0.0.1",port) ? 0 : 1;
}

