# Classbook
Double-click **start.bat** on Windows to launch the included local server and open http://127.0.0.1:8787 in your browser. The included executables require no compiler. Run student.exe separately for the original six-option console demo.

## Rebuild
Use a Windows C++17 compiler with the Windows SDK or MinGW-w64 headers. From this directory:

    g++ -std=c++17 -O2 main.cpp -o student.exe
    g++ -std=c++17 -O2 server.cpp -o dashboard.exe -lws2_32

The verified build used Zig 0.13's C++ driver (`zig c++` in place of `g++`). The vendor folder includes cpp-httplib 0.22.0 and nlohmann/json 3.12.0; no package installation is needed to run the dashboard.

## Use
Add a student from any page. Click a student's name to inspect, edit, delete or print the individual report. Search and filter in Students. Reports provides class printing and CSV export. Dashboard statistics refresh after each saved change. The register supports 100 students. Grades use the unrounded percentage.

The web server binds to loopback and stores records in students.json in its working directory. Keep that file when upgrading. Close dashboard.exe in Task Manager to stop the server. The console keeps its original session-only behavior. Both executables compile the same academic.h.

## REST interface
GET /api/students returns the register and C++ summary. POST /api/students adds a record, PUT /api/students/{id} edits it, DELETE /api/students/{id} removes it. Send JSON fields name, roll, marks (five numbers) and attendance for writes. Mutations require the X-Academic-Client header set to dashboard. The service is intended for a single local workspace.
