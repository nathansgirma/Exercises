# Exercises

![C](https://img.shields.io/badge/C-C99-A8B9CC?style=for-the-badge&logo=c&logoColor=white)
![Python](https://img.shields.io/badge/python-3.10%2B-3776AB?style=for-the-badge&logo=python&logoColor=white)
![JavaScript](https://img.shields.io/badge/javascript-ES6-F0DB4F?style=for-the-badge&logo=javascript&logoColor=white)

Coursework exercises from my Information Technology studies at Metropolia University of Applied Sciences (Smart IoT Systems, IoT and Networks). Everything is grouped by language.

## C

Exercises from the course *C Programming in IoT Devices*.

- `C/exercises/` has the weekly tasks (`Exer1.c` to `Exer21.c`) and the text files some of them read. `Exer20.c` uses the small debug-print helper in `debug.c` / `debug.h`.
- `C/car-sales/` is the course project: a command-line car sales manager. It loads and saves records in `cars.csv`, adds cars, and reports profit and time to sell.

Build and run one exercise:

```bash
cd C/exercises
gcc Exer1.c -o exer1 && ./exer1
gcc Exer20.c debug.c -o exer20 && ./exer20
```

Build the car sales project:

```bash
cd C/car-sales
gcc main.c functions.c -o car_sales && ./car_sales
```

## Python

- `Python/software01/` has tasks from Software 1, organised by module (`Module01` to `Module08`).
- `Python/software02/` has tasks from Software 2 (`Module09` to `Module13`), covering classes, HTTP requests and a small Flask API.
- `Python/math-labs/` has Jupyter notebooks from the maths Python labs.

Some tasks need extra libraries:

```bash
pip install mysql-connector-python flask requests geopy numpy
```

The database tasks in Module 8 and Module 13 expect a local MySQL database. Put your own credentials where the code says `YOUR_DB_PASSWORD`.

Run a task:

```bash
python Python/software01/Module04/task0001.py
```

## Web

HTML and JavaScript exercises, organised by module (`Web/Module-01` to `Web/Module-04`). Open any `.html` file in a browser to run it. `Module-03` starts from the course's starter files.
