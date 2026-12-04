# Algorithm
1. Start with zero records. Read a menu choice and reject anything outside the six whole-number choices.
2. For Add, check capacity, read a name and retry the roll number until unique. Read five marks and attendance, retrying any invalid field.
3. Sum the marks, divide by five for average and divide by 500 then multiply by 100 for percentage. Assign A, B, C or D at descending cutoffs 80, 70, 60 and 50. Otherwise assign F.
4. Pass at 50% or above. Set shortage to the positive gap below 75% attendance, otherwise zero. Assign High for percentage below 50 or attendance below 75. Otherwise assign Medium for percentage below 60 or attendance below 85. Assign Low in all remaining cases. Save by increasing the record count.
5. For options 2–5, check that records exist. Display all records, search by roll, display each risk assessment or calculate the class summary according to the selected option.
6. Divide summed percentages by record count for the class average. Divide passes by record count and multiply by 100 for pass rate.
7. Return to the menu after every operation except Exit.

## Web flow
1. Load students.json and recalculate the stored records using the shared C++ calculation.
2. GET returns the register and summary. For POST or PUT, validate the name, roll, five scores and attendance; reject duplicates and out-of-range values. For DELETE, locate the selected ID.
3. Save the revised snapshot before confirming the change. If saving fails, keep the current records and return an error.
4. Refresh the interface from the API. Filter and sort the returned records locally; print the individual or class report, or export CSV.
