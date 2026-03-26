!!! A desktop application for simplifying Boolean expressions using the Quine-McCluskey algorithm.
This project is built with C and Python. I used Python (PyQt6) to design the frontend and C for the backend.

Structure:
string_utils.c → C source code for Quine-McCluskey algorithm
string_utils.dll → Compiled library to integrate with string_wrapper.py
string_wrapper.py → Python file to connect C library with Python
GUI.ui → Frontend UI design file
GUI.py → Frontend file converted to Python to integrate with string_wrapper.py
main.py → Main file that calls string_wrapper.py to execute the program

Run programs:
Option 1: Run main.exe in the dist folder
Option 2: Run main.py file