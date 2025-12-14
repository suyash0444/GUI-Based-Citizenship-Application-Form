GUI Based Citizenship Registration System (CAS)

Project Overview

The Citizenship Registration System (CAS) is a secure, cross-platform desktop application developed to digitize and streamline the application and review process for citizenship registration. Built using C++ and the Qt Framework, CAS replaces error-prone, manual paper workflows with an efficient, role-based digital system, ensuring data integrity and regulatory compliance.

Key Features

CAS enforces strict separation of duties and provides specialized features for two distinct roles:

1. Applicant (User) Features

Secure Registration: Allows new applicants to create accounts with mandatory data input.

Compliance Validation: Strictly enforces the legal age requirement ($\mathbf{\ge 16}$ years old) during registration, preventing invalid applications.

Application Submission: Submits a formal application, setting the status to "Pending."

Real-Time Status Check: Allows the applicant to view their current status (Pending, Approved, or Rejected) instantly.

2. Administrator (Admin) Features

Role-Based Access Control (RBAC): Separate login enforced against dedicated admin credentials.

Application Review: Allows administrators to view, load, and review pending application details.

Decision Workflow: Securely change an applicant's status to "Approved" or "Rejected."

Technical Architecture & Highlights

The system is designed for high performance, utilizing native C++ power, and focuses heavily on data integrity through custom file management strategies.

Core Structure

Language & Framework: C++ and the Qt Framework (Qt Widgets).

Architecture: Follows a strong separation of concerns (similar to MVC).

Model (User.h): Defines data structures (User, Admin) and core business logic (validate_age).

Controller/View (MainWindow.cpp): Handles the UI rendering and user interactions (Signals and Slots).

Navigation: Uses a central QStackedWidget to manage all screens within a single window, ensuring fluid, zero-latency transitions.

Critical Technical Solutions

Solution

Description

Benefit

Atomic File Update Strategy

Implemented for critical status changes. Writes all data to a temporary file, deletes the original, and renames the temp file, ensuring transactional integrity.

Guaranteed Data Integrity: Prevents file corruption during crashes or interruptions.

Hybrid Delimiter System

Uses both space delimiters (for fixed fields) and the **pipe character (`

`)** for fields that may contain spaces (e.g., Administrator Education Level).

File Persistence

Data is stored in two simple flat files (users.txt and admins.txt).

Simple setup and high-speed I/O operations.

Getting Started

Prerequisites

To build and run this project, you need:

C++ Compiler: Supporting C++17 or later (e.g., GCC, Clang, MSVC).

Qt Framework: Version 5 or 6 (specifically Qt Widgets module).

Building the Project

The project is typically managed using a .pro file (Qt's QMake) or CMake.

Clone the Repository:

git clone [https://github.com/suyash0444/CAS-Citizenship-System.git](https://github.com/suyash0444/CAS-Citizenship-System.git)
cd CAS-Citizenship-System


Use QMake (Standard Qt Build):

# Assuming you have qmake in your PATH
qmake CAS-Citizenship-System.pro
make


Run the Application:

./CAS-Citizenship-System


Future Enhancements

The primary focus for future development involves scaling the application and enhancing security:

Database Migration: Transition from flat-file storage to a relational database (e.g., SQLite) to support higher user volume and complex querying.

Password Hashing: Implement robust cryptographic hashing (e.g., bcrypt) for storing credentials to prevent plain-text exposure.

Advanced Workflow: Introduce a multi-stage review process (e.g., "Documentation Pending," "Interview Scheduled").

License

This project is licensed under the MIT License - see the LICENSE file  for details.
