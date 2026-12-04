const $ = id => document.getElementById(id);
const escapeText = value => String(value).replace(/[&<>"']/g, c => ({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));
const pct = value => Number(value.toFixed(2)) + "%";
const titles = {dashboard:"Class overview",students:"Student records",risk:"Academic risk analysis",reports:"Class performance report"};
let students = [], summary, page, timer;
const modal = $("modal"), content = $("content");
function toast(message) {
    $("toast").textContent = message;
    $("toast").classList.add("show");
    clearTimeout(timer);
    timer = setTimeout(() => $("toast").classList.remove("show"),2500);
}
function theme(dark) {
    document.body.classList.toggle("dark",dark);
    $("theme").querySelector("span").textContent = dark ? "Light mode" : "Dark mode";
    localStorage.setItem("theme",dark ? "dark" : "light");
}
theme(localStorage.getItem("theme")==="dark");
$("theme").onclick = () => theme(!document.body.classList.contains("dark"));
$("collapse").onclick = () => document.body.classList.toggle("compact");
$("close").onclick = () => modal.close();
function openModal(title,html) {
    $("modalTitle").textContent = title;
    content.innerHTML = html;
    if (!modal.open) modal.showModal();
}
async function api(path,method="GET",body) {
    const options = {method,headers:{"X-Academic-Client":"dashboard"}};
    if (body) { options.headers["Content-Type"]="application/json"; options.body=JSON.stringify(body); }
    const res=await fetch("/api/students"+path,options);
    const data=await res.json();
    if (!res.ok) throw Error(data.error || "Request failed");
    return data;
}
async function refresh() {
    try {
        const data=await api("");
        students=data.students; summary=data.summary;
        $("connection").textContent="Local server connected";
        render();
    } catch {
        $("connection").textContent="Disconnected";
        $("view").innerHTML='<p class="empty">Cannot reach the local server. Run start.bat and retry.</p><button id="retry">Retry</button>';
        $("retry").onclick=refresh;
    }
}
function metrics() {
    const s=summary;
    return '<div class="metrics">'+[["Total students",s.count],["Class average",s.count?pct(s.average):"—"],["Pass rate",s.count?pct(s.passRate):"—"],["Failed students",s.failed],["Average attendance",s.count?pct(s.attendance):"—"],["High-risk students",s.risks.High]].map(([label,n])=>'<article class="metric"><small>'+label+'</small><strong>'+n+'</strong></article>').join("")+'</div>';
}
function chart(title,counts) {
    return '<article class="panel"><h2>'+title+'</h2>'+Object.entries(counts).map(([key,n])=>'<div class="barrow"><span>'+key+'</span><div class="track"><b style="width:'+100*n/(summary.count||1)+'%"></b></div><strong>'+n+'</strong></div>').join("")+'</article>';
}
function charts() {return '<div class="grid">'+chart("Grade distribution",summary.grades)+chart("Risk distribution",summary.risks)+'</div>';}
function badge(s) {return '<span class="badge '+s.risk+'">'+s.risk+'</span>';}
function table(rows) {
    if (!rows.length) return '<p class="empty">'+(students.length?"No matching students.":"No student records yet. Add a student to see results.")+'</p>';
    return '<div class="scroll"><table><thead><tr><th>Student</th><th>Roll number</th><th>Score</th><th>Grade</th><th>Attendance</th><th>Risk</th></tr></thead><tbody>'+rows.map(s=>'<tr><td><button class="link" data-detail="'+s.id+'">'+escapeText(s.name)+'</button></td><td>'+escapeText(s.roll)+'</td><td>'+pct(s.percentage)+'</td><td>'+s.grade+'</td><td>'+pct(s.attendance)+'</td><td>'+badge(s)+'</td></tr>').join("")+'</tbody></table></div>';
}
function select(id,label,options) {
    return '<select aria-label="'+label+'" id="'+id+'"><option value="">'+label+'</option>'+options.map(v=>'<option>'+v+'</option>').join("")+'</select>';
}
function filtered() {
    const q=$("search").value.trim().toLowerCase();
    const rows=students.filter(s=>(s.name+" "+s.roll).toLowerCase().includes(q) && ["grade","risk","status"].every(k=>!$(k).value || $(k).value===s[k]));
    const key={Marks:"total",Percentage:"percentage",Attendance:"attendance"}[$("sort").value];
    if (key) rows.sort((a,b)=>b[key]-a[key]);
    $("list").innerHTML=table(rows);
}
function advice(s) {
    const reasons=[], actions=[];
    if (s.percentage<60) {reasons.push("Score below "+(s.percentage<50?"50%":"60%"));actions.push("Review the lowest-scoring subject with a tutor.");}
    if (s.attendance<85) {reasons.push("Attendance below "+(s.attendance<75?"75%":"85%"));actions.push("Plan attendance for upcoming classes.");}
    if (!reasons.length) {reasons.push("Score and attendance meet the low-risk thresholds");actions.push("Maintain current study and attendance habits.");}
    return '<p>'+reasons.join(" · ")+'.</p><p class="muted">'+actions.join(" ")+'</p>'+(s.shortage?'<p><b>Attendance warning</b> · '+Number(s.shortage.toFixed(2))+' points below the minimum.</p>':'');
}
function render() {
    page=location.hash.slice(1);
    if (!Object.hasOwn(titles,page)) page="dashboard";
    $("title").textContent=titles[page];
    document.querySelectorAll("nav a").forEach(a=>a.classList.toggle("active",a.hash==="#"+page));
    if (!summary) return;
    const v=$("view");
    if (page==="dashboard") v.innerHTML=metrics()+charts()+'<article class="panel"><div class="row"><h2>Recent student records</h2><a href="#students">View all</a></div>'+table(students.slice(-5).reverse())+'</article>';
    if (page==="students") {
        v.innerHTML='<article class="panel"><h2>Class register</h2><div class="filters"><input id="search" type="search" aria-label="Search students" placeholder="Search name or roll number">'+select("grade","All grades",["A","B","C","D","F"])+select("risk","All risks",["High","Medium","Low"])+select("status","All statuses",["Pass","Fail"])+select("sort","Sort highest first",["Marks","Percentage","Attendance"])+'</div><div id="list"></div></article>';
        $("search").oninput=filtered;
        for(const k of ["grade","risk","status","sort"]) $(k).onchange=filtered;
        filtered();
    }
    if (page==="risk") v.innerHTML=["High","Medium","Low"].map(level=>'<article class="panel"><div class="row"><h2>'+level+' risk</h2><span class="badge '+level+'">'+summary.risks[level]+'</span></div>'+ (students.filter(s=>s.risk===level).map(s=>'<section class="riskcard"><hr><button class="link" data-detail="'+s.id+'">'+escapeText(s.name)+' · '+escapeText(s.roll)+'</button>'+advice(s)+'</section>').join("")||'<p class="empty">No students in this group.</p>')+'</article>').join("");
    if(page==="reports") {
        v.innerHTML='<div class="actions"><button id="print">Print class report</button><button id="export">Export CSV</button></div>'+metrics()+charts()+'<article class="panel"><h2>Attendance analysis</h2><p>'+summary.warnings+' below the 75% minimum · '+(summary.count-summary.warnings)+' meet the minimum.</p></article><article class="panel"><div class="row"><h2>Individual reports</h2><a href="/assets/flowchart.png">Program flowchart</a></div>'+table(students)+'</article>';
        $("print").onclick=()=>window.print(); $("export").onclick=exportCSV;
    }
}
function detail(s) {
    openModal("Student report",'<h3>'+escapeText(s.name)+' · '+escapeText(s.roll)+'</h3><p>Grade '+s.grade+' · '+s.status+' · '+badge(s)+'</p><p>Marks (subjects 1–5): '+s.marks.join(", ")+'</p><p>Total '+Number(s.total.toFixed(2))+'/500 · Average '+Number(s.average.toFixed(2))+' · Score '+pct(s.percentage)+'</p><p>Attendance '+pct(s.attendance)+'</p>'+advice(s)+'<div class="actions"><button id="edit">Edit student</button><button id="remove">Delete</button><button id="printOne">Print report</button></div>');
    $("printOne").onclick=()=>window.print(); $("edit").onclick=()=>form(s);
    $("remove").onclick=()=>{
        openModal("Delete student?",'<p>Delete '+escapeText(s.name)+' ('+escapeText(s.roll)+') from this class?</p><div class="actions"><button id="cancel">Cancel</button><button id="confirm">Delete record</button></div><p class="error" id="error" role="alert"></p>');
        $("cancel").onclick=()=>detail(s);
        $("confirm").onclick=()=>commit("/"+s.id,"DELETE",null,"Record deleted");
    };
}
document.addEventListener("click",e=>{
    const target=e.target.closest("[data-detail]");
    if(target) detail(students.find(s=>s.id===Number(target.dataset.detail)));
});
function form(s) {

    function input(label,key,value,numeric=false) {
        return '<label>'+label+'<input required name="'+key+'" '+(numeric?'type="number" min="0" max="100" step="any"':'maxlength="160"')+' value="'+escapeText(value??"")+'"></label>';
    }
    openModal(s?"Edit student":"Add student",'<form id="entry">'+input("Full name","name",s?.name)+input("Roll number","roll",s?.roll)+'<div class="fields">'+Array.from({length:5},(_,i)=>input("Subject "+(i+1)+" marks","m"+i,s?.marks[i],true)).join("")+input("Attendance (%)","attendance",s?.attendance,true)+'</div><p class="error" id="error" role="alert"></p><button class="primary">Save student</button></form>');
    $("entry").onsubmit=e=>{
        e.preventDefault();
        const f=new FormData(e.target);
        commit(s?"/"+s.id:"",s?"PUT":"POST",{name:f.get("name"),roll:f.get("roll"),attendance:Number(f.get("attendance")),marks:Array.from({length:5},(_,i)=>Number(f.get("m"+i)))},"Student saved");
    };
}
async function commit(path,method,body,message) {
    const button=content.querySelector("button.primary, #confirm");
    button.disabled=true;
    const label=button.textContent;
    button.textContent=method==='DELETE'?'Deleting…':'Saving…';
    try {await api(path,method,body); modal.close(); await refresh(); toast(message);}
    catch(e){$("error").textContent=e.message;button.disabled=false;button.textContent=label;}
}
function exportCSV() {
    const fields=["roll","name","marks","attendance","total","average","percentage","grade","status","risk","shortage"];
    function cell(v) {
        let value=String(v);
        if (/^[=+@\-\t\r]/.test(value)) value="'"+value;
        return '"'+value.replaceAll('"','""')+'"';
    }
    const lines=[fields,...students.map(s=>fields.map(k=>s[k]))];
    const url=URL.createObjectURL(new Blob(["\uFEFF"+lines.map(row=>row.map(cell).join(",")).join("\r\n")],{type:"text/csv;charset=utf-8"}));
    const a=document.createElement("a");a.href=url;a.download="class-performance.csv";a.click();setTimeout(()=>URL.revokeObjectURL(url),1000);
}
$("add").onclick=()=>form(null);
window.onhashchange=render;
refresh();


