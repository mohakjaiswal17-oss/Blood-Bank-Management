# Blood Bank Donor Registry & Unit Matcher

A menu-driven **C++ OOPS lab project** that manages blood donor details, records donations, checks blood-group compatibility, processes blood requests, and monitors blood stock.

## Project Details

- **Language:** C++
- **Level:** Medium
- **Application type:** Console-based
- **Compiler standard:** C++11 or later
- **Header file used:** `iostream` only

## Features

1. Register new blood donors.
2. View registered donor details.
3. Record blood donations and update the donor's last donation date.
4. Request blood for a patient.
5. Check stock for all eight blood groups.
6. Generate a blood bank summary report.
7. View donation and request history.
8. Display a low-stock warning when any blood group has fewer than 5 units.

## Blood Groups and Initial Stock

The program starts with 20 units for each blood group:

| Blood Group | Initial Units |
|---|---:|
| A+ | 20 |
| A- | 20 |
| B+ | 20 |
| B- | 20 |
| AB+ | 20 |
| AB- | 20 |
| O+ | 20 |
| O- | 20 |
| **Total** | **160** |

The program keeps a minimum reserve of 2 units per blood group. A request cannot reduce a group's stock below this reserve. The low-stock warning is displayed when stock is **below 5 units**.

## OOPS Concepts Used

| Concept | Where it is used |
|---|---|
| Classes and Objects | `Donor`, `BloodGroupStock`, `BloodRequest`, and `BloodBank` |
| Constructors | Initialize donor, stock, request, and blood bank objects |
| Static Data Member | `totalUnits` tracks the total stock across all blood groups |
| Constant Data Member | `minimumSafeStock` stores the minimum reserve for each blood group |
| Array of Objects | Arrays store donor records, blood stock objects, and blood requests |
| Exception Handling | `StockException` handles invalid entries and stock-related errors |
| Const Member Functions | Display and getter functions that do not modify object data |

## Project Menu

When the program runs, it displays these options:

```text
1. Register New Donor
2. View All Donors
3. Record Blood Donation
4. Request Blood
5. Check Blood Stock
6. Generate Blood Bank Report
7. View Donation & Request History
8. Exit
```

## How to Compile and Run

### Windows (Command Prompt / PowerShell)

Open the folder containing `Blood_Bank_Project_Clean.cpp` and run:

```bash
g++ -std=c++11 Blood_Bank_Project_Clean.cpp -o BloodBank.exe
```

Then start the program:

```bash
BloodBank.exe
```

### Linux / macOS

```bash
g++ -std=c++11 Blood_Bank_Project_Clean.cpp -o BloodBank
./BloodBank
```

You can also open the source file in Code::Blocks, Dev-C++, or Visual Studio Code with a C++ compiler configured.

## How to Use

1. Run the program.
2. Enter a menu number from 1 to 8.
3. Follow the prompts shown on the screen.
4. Use **Record Blood Donation** to add donated units to the stock.
5. Use **Request Blood** to issue compatible blood units.
6. Select **Check Blood Stock** to view current stock and low-stock warnings.
7. Select **Exit** to close the application.

### Input Notes

- Enter donor and patient names without spaces. Use `_` in place of a space if needed.
- Enter one of the supported blood groups: `A+`, `A-`, `B+`, `B-`, `AB+`, `AB-`, `O+`, or `O-`.
- Donor age must be between 18 and 65.
- A donor must be registered before their donation can be recorded.
- Menu input must be a number from 1 to 8.

## Error Handling

The program handles cases such as:

- Entering a non-numeric menu choice.
- Selecting a menu option outside the range 1–8.
- Entering an unsupported blood group.
- Registering a donor outside the permitted age range.
- Recording a donation for an unknown donor ID.
- Entering zero or a negative number of units.
- Requesting more compatible blood than can be issued while preserving the minimum reserve.

## Important Project Notes

- Donor records, requests, stock, and transaction history are stored in arrays while the program is running.
- Data is **not saved permanently**. All records and stock changes reset when the program is closed.
- Blood compatibility in this project is a simplified educational example for red-cell donation. Real transfusions require laboratory testing, cross-matching, and qualified medical supervision.
- The minimum reserve of 2 units is a project rule, not a medical guideline.

## Possible Future Improvements

- Save donor and transaction records in files or a database.
- Add search and update options for donor records.
- Allow names containing spaces.
- Add a graphical user interface.
- Add donor eligibility checks and more detailed donation history.

## Conclusion

The Blood Bank Donor Registry & Unit Matcher demonstrates how C++ object-oriented programming can be applied to a practical record-management problem. It combines donor registration, stock management, compatibility checking, request processing, reports, and exception handling in a single console application.

---

**Academic project:** OOPS Lab  
**Project title:** Blood Bank Donor Registry & Unit Matcher
