# Web verification
Chrome exercised the application against a separate local C++ server and temporary JSON store. All checks passed. Run documentation/web-test.py from the project folder with Python, Playwright and Chrome installed to repeat the browser tests.

| Check | Observed result |
|---|---|
| Two test students | 2 records, 57.5% average, 50% pass rate, 1 failure, 82% average attendance, 1 high risk |
| Grade and risk charts | B and F each 1; High and Low each 1; remaining groups 0 |
| Validation | Duplicate add and edit rejected; invalid marks, attendance, missing mark and blank name rejected |
| Management | Add, detail, edit, delete confirmation and cancellation worked. Search by name and roll, all filters and all sorts passed |
| Persistence | Edited attendance of 85% survived a server restart and browser reload |
| Reports | CSV download contained the saved student; class and individual print layouts rendered to PDF |
| Interface | Dark theme survived reload; sidebar toggled at mobile width; no JavaScript page errors |
| Production store | Empty after isolated tests |
