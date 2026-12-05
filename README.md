CSCE 1101 Assignment 3 - Mini Movie Database

Youssef Ahmed - 900231015 
Abdallah Ibrahim - 900231237

IMPORTANT DATASET STEP
The included data/movies.csv is a small starter sample so the program can be tested
immediately. The assignment requires at least 300 real records. Run this from the
project folder while connected to the internet:
    python data/convert_movies.py
It downloads the pinned vega-datasets v2.11.0 movies.json and replaces movies.csv
with the full 3,201-row dataset. Do this before submission. The script uses only
Python's standard library.

BUILD
Linux/macOS:
    g++ -std=c++11 main.cpp Record.cpp HashIndex.cpp AVLIndex.cpp Database.cpp -o mini_db
    ./mini_db
Windows MinGW:
    g++ -std=c++11 main.cpp Record.cpp HashIndex.cpp AVLIndex.cpp Database.cpp -o mini_db.exe
    mini_db.exe
Run from this folder so data/movies.csv can be found.

COMMAND FILE
At the prompt, type: run sample_commands.txt

SOURCE
Vega Datasets, version 2.11.0, movies.json, University of Washington Interactive Data Lab.
https://github.com/vega/vega-datasets 
https://www.npmjs.com/package/vega-datasets
BSD-3-Clause licence.
