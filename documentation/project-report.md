# Project 3 · Student academic performance
## Objective and method
The console application summarizes marks and attendance and identifies students who may need support. Five equally weighted subjects contribute up to 500 marks. The website presents example runs and the decision rules.

Each array index identifies one student. The second index in marks selects a subject. Functions separate input, search, record entry, display and summary. A for loop visits each subject or stored student. The do-while loop keeps the menu available until Exit. Switch selects the operation.

The input reader checks a whole line for a numeric value and rejects trailing text. The nested if in the menu checks whether a reporting option has any records. The grade ladder compares percentages from highest cutoff to lowest. Logical OR allows either attendance or marks to trigger risk. The ternary operator chooses between two values for pass status and shortage.

## Calculations and output
For marks 70, 80, 90, 60 and 75, total is 375, average is 375 / 5 = 75 and percentage is 100 × 375 / 500 = 75%. With 90% attendance the result is B, Pass, Low risk and zero shortage. Shortage is measured in percentage points below 75%. Class average uses the sum of percentages divided by record count. Pass rate uses 100 times the pass count divided by record count.

## Limitations
The fixed arrays hold 100 students. Records are cleared when the process exits. Results display two decimal places. Classification uses the calculated value before display rounding.

## Viva practice
- Why use a string for roll number? It preserves leading zeros and permits letters.
- Why check High first? A student can meet both High and Medium conditions, and the more serious result takes priority.
- Why test the count before summary? An empty class has no denominator.
- Can a passing student have high risk? Yes. Attendance below 75% makes the risk high even with passing marks.
- Why use 100.0 for pass rate? Floating-point arithmetic preserves fractional percentages.

## Web application
The browser requests the class register from a loopback C++ REST server. The server validates each submitted field and checks roll uniqueness before saving. Both programs call calculate() in academic.h. The server groups the calculated records by grade and risk, counts failures and attendance warnings, and averages percentages and attendance. Empty classes return zero counts and display a dash for unavailable averages.

A shared lock orders access to the register while HTTP workers serve browser requests. The server writes the next JSON snapshot to a temporary file and replaces students.json before updating the in-memory register. The browser handles navigation, search, filtering, sorting, report formatting and printing. The original console retains its session-only storage. See assets/flowchart.png for the program flow.

