# Employee Management System

A C-based employee management system for testing code review tools.

## Features

- Employee CRUD operations
- Department management
- Salary calculation with tax and deductions
- Report generation in multiple formats (TEXT, CSV, JSON)

## Project Structure

```
.
├── include/
│   ├── employee.h      # Employee data structures and API
│   ├── department.h    # Department management API
│   ├── salary.h        # Salary calculation API
│   ├── report.h        # Report generation API
│   └── utils.h         # Utility functions
├── src/
│   ├── employee.c      # Employee management implementation
│   ├── department.c    # Department management implementation
│   ├── salary.c        # Salary calculation implementation
│   ├── report.c        # Report generation implementation
│   ├── utils.c         # Utility functions implementation
│   └── main.c          # Main program
└── Makefile
```

## Building

```bash
make
```

## Running

```bash
make run
```

## Clean

```bash
make clean
```
