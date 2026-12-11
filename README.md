# Online Garage Management System

A console-based **Online Garage Management System** developed in the **C programming language** for the **SE133 – Software Development Capstone Project**.

The program provides separate portals for the Owner, Manager, Mechanic, and Customer. It manages user accounts, service bookings, mechanic assignments, spare-parts inventory, job status, payments, receipts, and customer feedback using linked lists and text files.

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [User Roles and Available Operations](#2-user-roles-and-available-operations)
3. [Service Packages](#3-service-packages)
4. [Booking Status](#4-booking-status)
5. [Technologies and C Concepts](#5-technologies-and-c-concepts)
6. [How to Compile and Run](#6-how-to-compile-and-run)
7. [Default Login Accounts](#7-default-login-accounts)
8. [Default Spare-Parts Data](#8-default-spare-parts-data)
9. [Input Validation](#9-input-validation)
10. [Data Files](#10-data-files)
11. [Main Program Structure](#11-main-program-structure)
12. [Developer Menu](#12-developer-menu)
13. [Project Information](#13-project-information)
14. [Notes and Limitations](#14-notes-and-limitations)

---

## 1. Project Overview

The program starts with a main menu that provides these options:

- Login to Portal
- Create Customer Account
- View Service Packages (Guest)
- About Us (Group 2)
- Exit

After a successful login, the program opens a portal according to the logged-in user's role.

### Main Modules

- User login and customer registration
- Profile viewing and updating
- Service package viewing and booking
- Customer booking history
- Booking approval and mechanic assignment
- Mechanic job tracking and status updates
- Spare-parts inventory management
- Service bill payment and text receipt generation
- Customer feedback
- Staff management and financial report

## 2. User Roles and Available Operations

The following operations are taken from the menus and functions in the C source file.

### Owner Portal

- View My Profile
- Update Info (Password / Phone)
- Hire New Manager / Mechanic
- View All Managers
- View All Mechanics
- View All Customers (Users)
- Block / Unblock User
- View Financial Report
- View All Bookings
- Logout

### Manager Portal

- View My Profile
- Update Info (Password / Phone)
- View All Bookings
- Approve Booking & Assign Mechanic
- Manage Spare Parts Inventory
- Logout

The inventory menu provides these operations:

- View Parts
- Add Part
- Restock

### Mechanic Portal

- View My Profile
- Update Info (Password / Phone)
- View My Assigned Jobs
- Update Job Status
- Add Used Spare Parts
- Logout

A mechanic can update an assigned job to **Working** or **Completed**. When spare parts are added to a booking, their cost is added to that booking's parts bill and the inventory quantity is reduced.

### Customer Portal

- View My Profile
- Update Info (Password / Phone)
- View Service Packages
- Book a Service
- View My Bookings
- Pay Service Bill (.txt Receipt)
- Give Feedback
- Logout

During service booking, a customer can choose the saved vehicle or enter another vehicle. The customer selects a service package and enters a short problem description.

A customer can pay for their own booking after its status becomes **Completed**. After successful payment, the program creates a text receipt. Feedback is accepted for the customer's own completed booking.

## 3. Service Packages

The package names and prices below are displayed by the `viewPackages()` function.

| Service Package | Bike (Tk) | Car (Tk) | Truck (Tk) |
|---|---:|---:|---:|
| Foam Wash | 300 | 600 | 1,200 |
| Oil Change | 500 | 1,000 | 2,000 |
| Brake Repair | 700 | 1,800 | 3,500 |
| Full Engine Fix | 1,000 | 3,000 | 5,000 |

**Vehicle selection:** The program offers Bike, Car, Truck, and Microbus as vehicle types. In the current booking-price calculation, Bike and Truck have their own rates; other vehicle types, including Microbus, use the Car rate.

## 4. Booking Status

The program uses these booking status values:

| Status Code | Status |
|---:|---|
| 1 | Pending |
| 2 | Approved |
| 3 | Working |
| 4 | Completed |
| 5 | Cancelled |

A new booking is initially saved with status **Pending**. The Manager's approval-and-assignment operation changes the booking status to **Approved** and stores the selected mechanic's ID and name. The Mechanic can then update the assigned job to **Working** or **Completed**.

## 5. Technologies and C Concepts

| Area | Used in the source code |
|---|---|
| Programming language | C |
| Header files | `stdio.h`, `stdlib.h`, `string.h`, `ctype.h` |
| User-defined types | `struct User`, `struct Booking`, `struct Part`, `struct Feedback` and node structures |
| Data structures | Singly linked lists |
| Dynamic memory | `malloc()` and `free()` |
| File handling | `fopen()`, `fscanf()`, `fprintf()`, `fclose()`, `remove()` |
| String handling | Functions from `string.h` |
| Character checking | Functions from `ctype.h` |
| Program organization | Functions and role-based menus |

## 6. How to Compile and Run

### Requirements

- GCC compiler (or another compatible C compiler)
- Terminal or command prompt
- Source file: `garage_human_readable.c`

### Step 1: Clone the Repository

```bash
git clone <your-repository-url>
```

### Step 2: Open the Project Folder

```bash
cd <project-folder>
```

### Step 3: Compile

```bash
gcc garage_human_readable.c -o garage
```

### Step 4: Run

**Linux:**

```bash
./garage
```

**Windows:**

```bash
garage.exe
```

If you use PowerShell:

```powershell
.\garage.exe
```

The program creates its initial user and spare-parts files when they do not already exist. Run the executable from the folder where you want the text data files to be stored.

## 7. Default Login Accounts

The `setupDefaultData()` function creates these accounts when `users.txt` does not exist.

| Role | Username | Password |
|---|---|---|
| Owner | `owner` | `owner123` |
| Manager | `mod` | `mod123` |
| Mechanic | `emp1` | `emp123` |
| Customer | `user1` | `user123` |

These are demonstration credentials defined in the source code. The program does not recreate the default accounts if `users.txt` already exists.

## 8. Default Spare-Parts Data

When `parts.txt` does not exist, the program initializes it with the following records:

| Part ID | Part Name | Price (Tk) | Initial Stock |
|---:|---|---:|---:|
| 501 | Engine_Oil | 1,500 | 20 |
| 502 | Brake_Pad | 1,200 | 15 |
| 503 | Air_Filter | 600 | 25 |
| 504 | Spark_Plug | 900 | 10 |
| 505 | Car_Battery | 6,500 | 8 |

The Manager can add parts and restock existing parts. The Mechanic can add used spare parts to an assigned booking.

## 9. Input Validation

The following validation rules are implemented in the customer registration and related validation functions:

| Field | Rule in the source code |
|---|---|
| Phone number | Exactly 11 digits and starts with `01` |
| NID | 10, 13, or 17 digits |
| Customer password | At least 6 characters, with at least one letter and one digit |
| Customer username | Checked against existing usernames during registration |
| Customer NID | Checked against existing NIDs during registration |

The customer registration flow also asks the user to confirm the password. Names, addresses, vehicle models, and short comments are entered as single tokens; the program prompts users to use underscores (`_`) instead of spaces in several of these fields.

## 10. Data Files

The program uses local text files in its working directory.

| File | Purpose in the program |
|---|---|
| `users.txt` | Stores user records, including role, account status, profile fields, and password hash. |
| `bookings.txt` | Stores booking, vehicle, mechanic assignment, status, service bill, parts bill, and payment information. |
| `parts.txt` | Stores spare-part IDs, names, prices, and stock quantities. |
| `feedbacks.txt` | Stores booking ID, customer name, rating, and comment. |
| `Receipt_<booking_id>.txt` | Generated receipt for a successfully paid booking. |

The program loads and saves user, booking, and spare-parts records using linked lists and text-file operations. Feedback is appended to `feedbacks.txt`. A receipt filename is generated from the booking ID, for example `Receipt_1001.txt`.

**Important:** Keep these data files in the program's working directory. Deleting them can remove saved application records.

## 11. Main Program Structure

The source file is organized into these main sections:

| Section | Related functions |
|---|---|
| Structures | `User`, `UserNode`, `Booking`, `BookingNode`, `Part`, `PartNode`, `Feedback` |
| Security and validation | `hashPassword()`, `isOnlyDigits()`, `isValidPhone()`, `isValidNID()`, `isValidPassword()` |
| File and linked-list operations | `loadUsers()`, `saveUsersToFile()`, `loadBookings()`, `saveBookingsToFile()`, `loadParts()`, `savePartsToFile()` |
| Authentication and profile | `loginUser()`, `registerCustomer()`, `viewProfile()`, `changePassword()`, `changePhone()` |
| Customer module | `viewPackages()`, `bookService()`, `viewMyBookings()`, `payBill()`, `giveFeedback()` |
| Mechanic module | `viewMyJobs()`, `updateJobStatus()`, `addPartsToJob()` |
| Manager module | `viewAllBookings()`, `approveAndAssign()`, `manageInventory()` |
| Owner module | `hireStaff()`, `viewUsersByRole()`, `blockUnblockUser()`, `viewIncomeReport()` |
| Program entry | `main()` |

## 12. Developer Menu

The source code contains an additional developer menu. It is opened by entering `9999` at the main menu and then providing the developer key defined in the source code.

The menu provides:

1. View Raw User Hashes
2. Factory Reset All `.txt` Files

The developer key in the current source code is `DEV2026`. The factory-reset option removes `users.txt`, `bookings.txt`, `parts.txt`, and `feedbacks.txt`, then calls `setupDefaultData()` to initialize default user and parts data again.

## 13. Project Information

| Item | Details |
|---|---|
| Project Name | Online Garage Management System |
| Course | SE133 – Software Development Capstone Project |
| Department | Software Engineering |
| University | Daffodil International University |
| Group | Group 2 |
| Supervisor | MD Shahdat Hosain (MSH) |

### Group Members

| Name | Student ID |
|---|---|
| Touhiduzzaman Anik | 253-35-091 |
| Sadakuzzaman | 253-35-508 |
| Maruf Billah | 253-35-220 |

## 14. Notes and Limitations

- This project is a terminal-based C application.
- The program stores application data in local text files; the source code does not connect to an external database.
- The `hashPassword()` function is a custom hash routine written in the project. It is not a production-grade password-hashing method and should not be used to protect real user accounts.
- The developer menu and its factory-reset operation are present in the source code.
- The README documents the behavior present in `garage_human_readable.c`; it does not describe features that are not implemented in that file.

---

**Online Garage Management System — Group 2, DIU SWE**
