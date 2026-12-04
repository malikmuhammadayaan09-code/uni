"""Run from the project folder. Test-only dependencies: Playwright and Chrome."""
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
from urllib.request import urlopen
from playwright.sync_api import sync_playwright, expect

root = Path.cwd()
url = "http://127.0.0.1:18787"
def state():
    return json.load(urlopen(url + "/api/students", timeout=2))

def start(folder):
    process = subprocess.Popen([root / "dashboard.exe", "18787"], cwd=folder)
    for _ in range(50):
        if process.poll() is not None:
            raise RuntimeError("Test server startup failed")
        try:
            state()
            return process
        except OSError:
            time.sleep(.1)
    process.kill()
    raise RuntimeError("Test server timeout")

with tempfile.TemporaryDirectory() as folder, sync_playwright() as pw:
    for f in ["index.html","app.js","style.css"]:
        shutil.copy(root / f,folder)
    server = start(folder)
    try:
        browser = pw.chromium.launch(channel="chrome",headless=True)
        p = browser.new_page()
        errors = []
        p.on("pageerror",lambda e: errors.append(str(e)))
        p.goto(url)
        expect(p.locator("#connection")).to_have_text("Local server connected")
        def add(name,roll,marks,a):
            p.locator("#add").click()
            for key,value in dict(name=name,roll=roll,attendance=a,**{"m"+str(i):v for i,v in enumerate(marks)}).items():
                p.locator('[name="'+key+'"]').fill(str(value))
            p.get_by_text("Save student",exact=True).click()
        add("Sara Ali","01",[70,80,90,60,75],90)
        expect(p.locator("dialog")).not_to_be_visible()
        add("Omar","02",[40]*5,74)
        expect(p.locator("dialog")).not_to_be_visible()
        assert state()["summary"] == dict(count=2,attendance=82,average=57.5,failed=1,passRate=50,warnings=1,grades=dict(A=0,B=1,C=0,D=0,F=1),risks=dict(High=1,Medium=0,Low=1))
        expect(p.locator(".metric strong").nth(1)).to_have_text("57.5%")
        add("Duplicate","01",[10]*5,10)
        expect(p.locator("#error")).to_contain_text("already exists")
        p.locator("#close").click()
        data=dict(name="Invalid",roll="x",marks=[101]*5,attendance=90)
        for changes in [{},{"marks":[1]*5,"attendance":-1},{"marks":["abc"]*5},{"marks":[1]*4},{"name":" ","marks":[1]*5}]:
            resp=p.request.post(url+"/api/students",data={**data,**changes},headers={"X-Academic-Client":"dashboard"})
            assert resp.status==400
        p.get_by_role("link",name="Students",exact=True).click()
        for q in ["sara","01"]:
            p.locator("#search").fill(q)
            expect(p.locator("tbody tr")).to_have_count(1)
            expect(p.locator("tbody")).to_contain_text("Sara Ali")
        p.locator("#search").fill("")
        for select,value in [("grade","F"),("risk","High"),("status","Fail")]:
            p.locator("#"+select).select_option(value)
            expect(p.locator("tbody tr")).to_have_count(1)
            expect(p.locator("tbody")).to_contain_text("Omar")
            p.locator("#"+select).select_option("")
        for key in ["Attendance","Marks","Percentage"]:
            p.locator("#sort").select_option(key)
            expect(p.locator("tbody tr").first).to_contain_text("Sara Ali")
        p.get_by_text("Omar",exact=True).click()
        p.locator("#edit").click()
        p.locator('[name="roll"]').fill("01")
        p.get_by_text("Save student",exact=True).click()
        expect(p.locator("#error")).to_contain_text("already exists")
        p.locator('[name="roll"]').fill("02")
        p.locator('[name="attendance"]').fill("85")
        p.get_by_text("Save student",exact=True).click()
        expect(p.locator("dialog")).not_to_be_visible()
        server.terminate(); server.wait()
        server=start(folder)
        p.reload()
        expect(p.locator("tbody")).to_contain_text("85%")
        assert len(state()["students"])==2
        p.get_by_role("link",name="Risk analysis").click()
        expect(p.locator(".riskcard").first).to_contain_text("Score below 50%")
        p.get_by_role("link",name="Reports").click()
        with p.expect_download() as download:
            p.locator("#export").click()
        assert "Sara Ali" in Path(download.value.path()).read_text("utf-8-sig")
        p.pdf(path=str(Path(folder)/"class.pdf"))
        p.get_by_text("Omar",exact=True).click()
        p.pdf(path=str(Path(folder)/"student.pdf"))
        p.locator("#remove").click()
        p.locator("#cancel").click()
        p.locator("#remove").click()
        p.locator("#confirm").click()
        expect(p.locator("tbody tr")).to_have_count(1)
        assert state()["summary"]["count"]==1
        p.locator("#theme").click()
        p.reload()
        expect(p.locator("body")).to_have_class("dark")
        p.set_viewport_size({"width":390,"height":844})
        p.locator("#collapse").click()
        p.locator("#collapse").click()
        assert not errors, errors
        browser.close()
        print("PASS: browser CRUD, search, filters, sorting, duplicate add/edit, validation, all summary fields, restart, risk, CSV, print rendering, theme and mobile navigation.")
    finally:
        server.terminate()
        server.wait()

