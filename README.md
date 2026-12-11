Online Garage Management System

A console-based Garage Management System developed in C as an
academic Software Development Capstone Project. It helps manage
customers, staff, service bookings, mechanic assignments, spare-parts
inventory, payments, receipts, and customer feedback.

The application uses role-based menus, singly linked lists, and
text-file storage to manage its records.
Table of Contents
- Project Overview
- User Roles and Features
- Booking Workflow
- Technologies and Concepts
- Getting Started
- Default Login Accounts
- Data Storage
- Input Validation
- Project Structure
- Security Notes and Limitations
- Academic Information
Project Overview
The Online Garage Management System provides a simple way to coordinate
common garage activities through a terminal.
Main Objectives
- Organize garage users according to their roles.
- Manage customer service bookings.
- Allow managers to approve bookings and assign mechanics.
- Track the progress of service jobs.
- Maintain a spare-parts inventory.
- Record service payments and generate receipts.
- Collect feedback from customers.
User Roles and Features
The system has four user roles. Each role has access to its own menu and
operations.
  Role                                Main Responsibilities
  Owner                           Manage staff accounts, view users,
block or unblock accounts, and view
booking and financial reports.

  Manager                         View bookings, approve service
requests, assign mechanics, and
manage spare-parts inventory.

  Mechanic                        View assigned jobs, update job
progress, and add spare parts used
for a job.
Customer                        Register and log in, manage profile
details, book services, track
bookings, pay bills, view receipts,
and submit feedback.
Customer Features
- Register a new customer account and log in.
- View and update profile information.
- Update phone number and password.
- View available service packages.
- Book a service using a saved vehicle or another vehicle.
- Track booking status and view assigned mechanic details.
- Pay a bill after the service is completed.
- Generate a text receipt after successful payment.
- Submit feedback for a completed booking.
Manager Features
- View service bookings.
- Approve pending bookings.
- Assign mechanics to approved bookings.
- View spare-parts inventory.
- Add new spare parts and restock existing parts.
Mechanic Features
- View profile information.
- View jobs assigned by the Manager.
- Update a job status to Working or Completed.
- Add spare parts used for an assigned job.
- View available spare parts and stock quantities.
Owner Features
- Hire Managers and Mechanics.
- View Manager, Mechanic, and Customer accounts.
- Block or unblock user accounts.
- View all bookings.
- View booking and financial reports.
Booking Workflow
A typical service booking follows this sequence:
1. Customer: Creates a booking by selecting a service and providing
   vehicle and problem details.
2. Manager: Reviews the booking, approves it, and assigns a
   mechanic.
3. Mechanic: Works on the assigned job and updates its progress.
4. Mechanic: Marks the job as completed when the work is finished.
5. Customer: Pays the bill after completion and receives a text
   receipt.
6. Customer: Can submit feedback for the completed booking.
Booking Status
Status Code Status      Meaning

          1 Pending     The booking is waiting for approval.
          2 Approved    The booking has been approved.
          3 Working     The mechanic is working on the job.
          4 Completed   The service job has been completed.
          5 Cancelled   The booking has been cancelled.
Technologies and Concepts
  Area                   Used In The Project
  Programming language   C
Standard libraries     stdio.h, stdlib.h, string.h, ctype.h
Data structures        Structures and singly linked lists
File handling          Reading and writing local text files
Program design         Functions and role-based menus
Validation             Phone number, NID, and password checks
Password handling      A custom password-hashing function
Getting Started
Requirements
Before running the project, make sure you have:
- A C compiler such as GCC.
- A terminal or command prompt.
- The project source file: garage_human_readable.c.
1. Clone the Repository
git clone <your-repository-url>
2. Open the Project Directory
cd <project-folder>
3. Compile the Program
gcc garage_human_readable.c -o garage
4. Run the Program
Linux / macOS
./garage
Windows
garage.exe
If you are using PowerShell, you may need:
.\garage.exe
Note: Run the program from the project directory so that its text
data files are created and read in the expected location.

Default Login Accounts
When the application initializes its user data for the first time, it
provides the following demonstration accounts:

  Role       Username   Password
  Owner      owner    owner123
Manager    mod      mod123
Mechanic   emp1     emp123
Customer   user1    user123
Important: These are sample credentials for project demonstration.
Do not use them for real accounts or sensitive information.

Data Storage
The application stores records in local text files in the program's
working directory.
  File                                Purpose
  users.txt                         User accounts, roles, profile
information, and password hashes.

  bookings.txt                      Booking details, assigned
mechanics, job status, and bill
information.

  parts.txt                         Spare-part names, prices, and stock
quantities.

  feedbacks.txt                     Customer ratings and feedback
comments.
Receipt_<booking_id>.txt          Receipt generated for a booking
after successful payment.
Some files are initialized automatically when needed; others are created
when the related feature is first used.

Keep the data files in the program's working directory. Back them up
if you need to preserve the saved records.
Input Validation
The program applies the following validation rules:
  Input                               Validation Rule
  Customer phone number               Must contain exactly 11 digits and
start with 01.

  NID number                          Must contain 10, 13, or 17 digits.
Password                            Must be at least 6 characters and
contain at least one letter and one
digit.
The program also restricts certain actions according to booking
ownership and status. For example, customers can pay only after a
booking is completed and can submit feedback for their own completed
bookings.
Project Structure
Garage-Management-System/
│
├── garage_human_readable.c    # Main C source code
├── README.md                  # Project documentation
│
├── users.txt                  # Created/used at runtime
├── bookings.txt               # Created/used at runtime
├── parts.txt                  # Created/used at runtime
├── feedbacks.txt              # Created when feedback is saved
│
└── Receipt_<booking_id>.txt   # Generated after successful payment
The .txt data files and receipt files are generated or updated while
the application runs; they do not need to be manually created before the
first run.
Security Notes and Limitations
- This is a command-line academic project. It does not use a web
  server or a database server.
- Application records are stored in local text files.
- The password-hashing function is a simple custom implementation for
  demonstration and is not suitable for production security.
- A real-world system should use a well-reviewed password-hashing
  algorithm, such as Argon2id, bcrypt, or scrypt, with
  appropriate salts and secure application design.
- The default credentials should never be used for real accounts.
Academic Information
  Item         Details
  Project      Online Garage Management System
Course       SE133 -- Software Development Capstone Project
Department   Software Engineering
University   Daffodil International University
Group        Group 2
Contributors
- Touhiduzzaman Anik
- Sadakuzzaman
- Maruf Billah
  
Online Garage Management System --- C Console Application
