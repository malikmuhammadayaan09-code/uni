from pathlib import Path
import subprocess
rows=[]
def test(title, inputs, checks):
    out=subprocess.run(["./student.exe"],input="\n".join(map(str,inputs+[6]))+"\n",text=True,capture_output=True,timeout=8,check=True).stdout
    for expected in checks:
        assert expected in out,(title,expected,out[-1000:])
    actual=[out[out.index(s):out.index(s)+len(s)] for s in checks]
    clean=lambda s:s.replace("|","/").replace("\n"," ")
    rows.append("| "+" | ".join(map(clean,[title,"; ".join(checks),"; ".join(actual),"Pass"]))+" |")
def add(n,r,m,a): return [1,n,r,*m,a]
s=add("Sara Ali","01",[70,80,90,60,75],90)
o=add("Omar","02",[40]*5,74)
test("Two example records; display, risk and summary",s+o+[2,4,5],["Sara Ali [01]","Total 375.00/500 | Average 75.00 | Percentage 75.00%","Grade B | Pass | Risk Low","Grade F | Fail | Risk High","Shortage 1.00 percentage points","Class average 57.50% | Pass rate 50.00%"])
for m,g in [(0,"F"),(49.9,"F"),(50,"D"),(59.9,"D"),(60,"C"),(69.9,"C"),(70,"B"),(79.9,"B"),(80,"A"),(100,"A")]:
    risk="High" if m<50 else "Medium" if m<60 else "Low"
    test(f"Five marks of {m}, attendance 85",add("Test","1",[m]*5,85)+[2],[f"Grade {g} | "+("Fail" if m<50 else "Pass")+f" | Risk {risk}"])
for a,r in [(0,"High"),(74.9,"High"),(75,"Medium"),(84.9,"Medium"),(85,"Low"),(100,"Low")]:
    test(f"Score 80, attendance {a}",add("Test","1",[80]*5,a)+[4],[f"Risk {r} | Shortage {max(0,75-a):.2f} percentage points"])
test("Reject 101, abc and 75abc before first mark; retry negative attendance",[1,"Test","1",101,"abc","75abc",70,70,70,70,70,-1,90,2],["Subject 1: Enter a number from 0 to 100.\n"*3,"Attendance (%): Enter a number from 0 to 100.","Total 350.00/500"])
test("Duplicate 01, retry with 02; search both and missing 03",s+[1,"Second","01","02",40,40,40,40,40,90,3,"01",3,"02",3,"03"],["Duplicate roll number.","Roll number: Sara Ali [01]","Roll number: Second [02]","Roll number not found."])
for c in range(2,6): test(f"Empty menu option {c}",[c],["No records."])
for c in [9,"abc","2.5"]: test(f"Invalid menu {c}",[c],["Choose 1 to 6.","Exiting."])
test("100 records then Add",sum((add("Test",str(i),[60]*5,85) for i in range(100)),[])+[1],["Records full."])
Path("documentation/test-cases.md").write_text("# Executed console tests\n\nEach row used a fresh process. Actual values are excerpts captured from standard output.\n\n| Input | Expected | Observed | Result |\n|---|---|---|---|\n"+"\n".join(rows)+"\n",encoding="utf-8")
print(len(rows),"passed")
