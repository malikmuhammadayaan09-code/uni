# Executed console tests

Each row used a fresh process. Actual values are excerpts captured from standard output.

| Input | Expected | Observed | Result |
|---|---|---|---|
| Two example records; display, risk and summary | Sara Ali [01]; Total 375.00/500 / Average 75.00 / Percentage 75.00%; Grade B / Pass / Risk Low; Grade F / Fail / Risk High; Shortage 1.00 percentage points; Class average 57.50% / Pass rate 50.00% | Sara Ali [01]; Total 375.00/500 / Average 75.00 / Percentage 75.00%; Grade B / Pass / Risk Low; Grade F / Fail / Risk High; Shortage 1.00 percentage points; Class average 57.50% / Pass rate 50.00% | Pass |
| Five marks of 0, attendance 85 | Grade F / Fail / Risk High | Grade F / Fail / Risk High | Pass |
| Five marks of 49.9, attendance 85 | Grade F / Fail / Risk High | Grade F / Fail / Risk High | Pass |
| Five marks of 50, attendance 85 | Grade D / Pass / Risk Medium | Grade D / Pass / Risk Medium | Pass |
| Five marks of 59.9, attendance 85 | Grade D / Pass / Risk Medium | Grade D / Pass / Risk Medium | Pass |
| Five marks of 60, attendance 85 | Grade C / Pass / Risk Low | Grade C / Pass / Risk Low | Pass |
| Five marks of 69.9, attendance 85 | Grade C / Pass / Risk Low | Grade C / Pass / Risk Low | Pass |
| Five marks of 70, attendance 85 | Grade B / Pass / Risk Low | Grade B / Pass / Risk Low | Pass |
| Five marks of 79.9, attendance 85 | Grade B / Pass / Risk Low | Grade B / Pass / Risk Low | Pass |
| Five marks of 80, attendance 85 | Grade A / Pass / Risk Low | Grade A / Pass / Risk Low | Pass |
| Five marks of 100, attendance 85 | Grade A / Pass / Risk Low | Grade A / Pass / Risk Low | Pass |
| Score 80, attendance 0 | Risk High / Shortage 75.00 percentage points | Risk High / Shortage 75.00 percentage points | Pass |
| Score 80, attendance 74.9 | Risk High / Shortage 0.10 percentage points | Risk High / Shortage 0.10 percentage points | Pass |
| Score 80, attendance 75 | Risk Medium / Shortage 0.00 percentage points | Risk Medium / Shortage 0.00 percentage points | Pass |
| Score 80, attendance 84.9 | Risk Medium / Shortage 0.00 percentage points | Risk Medium / Shortage 0.00 percentage points | Pass |
| Score 80, attendance 85 | Risk Low / Shortage 0.00 percentage points | Risk Low / Shortage 0.00 percentage points | Pass |
| Score 80, attendance 100 | Risk Low / Shortage 0.00 percentage points | Risk Low / Shortage 0.00 percentage points | Pass |
| Reject 101, abc and 75abc before first mark; retry negative attendance | Subject 1: Enter a number from 0 to 100. Subject 1: Enter a number from 0 to 100. Subject 1: Enter a number from 0 to 100. ; Attendance (%): Enter a number from 0 to 100.; Total 350.00/500 | Subject 1: Enter a number from 0 to 100. Subject 1: Enter a number from 0 to 100. Subject 1: Enter a number from 0 to 100. ; Attendance (%): Enter a number from 0 to 100.; Total 350.00/500 | Pass |
| Duplicate 01, retry with 02; search both and missing 03 | Duplicate roll number.; Roll number: Sara Ali [01]; Roll number: Second [02]; Roll number not found. | Duplicate roll number.; Roll number: Sara Ali [01]; Roll number: Second [02]; Roll number not found. | Pass |
| Empty menu option 2 | No records. | No records. | Pass |
| Empty menu option 3 | No records. | No records. | Pass |
| Empty menu option 4 | No records. | No records. | Pass |
| Empty menu option 5 | No records. | No records. | Pass |
| Invalid menu 9 | Choose 1 to 6.; Exiting. | Choose 1 to 6.; Exiting. | Pass |
| Invalid menu abc | Choose 1 to 6.; Exiting. | Choose 1 to 6.; Exiting. | Pass |
| Invalid menu 2.5 | Choose 1 to 6.; Exiting. | Choose 1 to 6.; Exiting. | Pass |
| 100 records then Add | Records full. | Records full. | Pass |
