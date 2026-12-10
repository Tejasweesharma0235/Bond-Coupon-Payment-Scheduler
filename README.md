Bond Coupon Payment Scheduler

Project Description

The Bond Coupon Payment Scheduler is a console-based C++ application that calculates and displays coupon payment schedules for different bonds.

The project uses Object-Oriented Programming (OOP) concepts such as:

- Structures
- Classes and Objects
- Function Overloading
- Constant Member Functions
- Exception Handling

It allows users to select a bond, choose a coupon payment frequency, and generate a payment schedule up to the bond's maturity date or a custom end date.

Features

1. Display Available Bonds
   
   - Shows bond ID, issuer, face value, coupon rate, and maturity date.

2. Annual Coupon Schedule
   
   - Generates an annual coupon payment schedule.

3. Custom Payment Frequency
   
   - Supports four payment frequencies:
     - 1 = Annual
     - 2 = Half-yearly
     - 4 = Quarterly
     - 12 = Monthly

4. Custom End Date
   
   - Generates coupon payments up to a user-specified date.

5. Coupon Calculation
   
   - Calculates coupon amounts using the Actual/365 Fixed day-count method.

6. Date Validation
   
   - Checks date format, valid days, months, and leap years.

7. Exception Handling
   
   - Handles invalid bond IDs, dates, frequencies, and other input errors.

Technologies Used

- Programming Language: C++
- Interface: Console-Based
- Concepts: Object-Oriented Programming (OOP)
- Compiler: GCC / G++ or any compatible C++ compiler

Classes and Structures

1. Date Structure

Stores the year, month, and day of a date.

2. Bond Structure

Stores bond information:

- Bond ID
- Issuer Name
- Face Value
- Coupon Rate
- Issue Date
- Maturity Date

3. CouponPayment Structure

Stores:

- Payment Date
- Number of Days
- Coupon Amount

4. Scheduler Class

Responsible for:

- Validating bond details
- Calculating coupon payments
- Generating payment schedules
- Displaying payment details

Function Overloading: The "schedule()" function has three overloaded versions to generate annual, frequency-based, and custom end-date schedules.

Constant Member Function: The "printSchedule()" function displays the payment schedule without modifying object data.

5. CouponDesk Class

Responsible for:

- Storing three predefined bonds
- Displaying available bonds
- Finding bonds using their IDs
- Providing the menu-driven interface
- Managing user interactions

Predefined Bonds

Bond ID| Issuer| Face Value| Coupon Rate
101| Government of India| Rs. 1,00,000| 7.25%
102| ABC Infrastructure Ltd.| Rs. 5,00,000| 8.00%
103| XYZ Finance Ltd.| Rs. 2,50,000| 6.50%

Coupon Calculation Formula

The project uses the following formula:

Coupon Amount = Face Value × (Coupon Rate / 100) × (Number of Days / 365)

Where:

- Face Value = Principal amount of the bond
- Coupon Rate = Annual interest rate
- Number of Days = Days in the coupon period
- 365 = Fixed days in a year

How to Run the Project

Step 1: Clone the Repository

git clone https://github.com/your-username/bond-coupon-payment-scheduler.git

Step 2: Open the Project Folder

cd bond-coupon-payment-scheduler

Step 3: Compile the Program

g++ main.cpp -o scheduler

Step 4: Run the Program

Windows:

scheduler.exe

Linux / macOS:

./scheduler

Main Menu

============================================
       BOND COUPON PAYMENT SCHEDULER
============================================

1. Display all bonds
2. Annual coupon schedule
3. Schedule using frequency
4. Schedule with custom end date
5. Exit

Enter choice:

Sample Usage

For example, select:

- Bond ID: 101
- Frequency: 2 (Half-yearly)

The program generates coupon payment dates and calculates the payment amount for each period.

Learning Outcomes

Through this project, we demonstrate:

- Understanding of structures and classes in C++.
- Implementation of function overloading.
- Use of constant member functions.
- Application of exception handling.
- Working with dates and leap years.
- Implementation of menu-driven console applications.
- Understanding of basic bond coupon calculations.

Project Information

- Project Name: Bond Coupon Payment Scheduler
- Language: C++
- Project Type: Individual Project
- Application Type: Console-Based

Author

Developed as an individual C++ academic project.
