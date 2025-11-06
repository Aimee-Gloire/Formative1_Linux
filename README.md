# System-Level Programming Assessment

This project contains 4 questions demonstrating the use of **C**, **Assembly**, **Python**, and **Shared Libraries** in system-level programming.

---

## Question 1: ELF Disassembler  

File: `q1.c`  
This C program takes the path to an ELF executable file as input.  
It uses the `objdump` command to extract the `.text` section of the binary and saves the disassembled code into a `.txt` file named after the ELF file.  

### How to Run

```bash
gcc q1.c -o q1
./q1 /bin/ls

```

---

## Question 2: ATM in Assembly  

File: `atm.asm`  
This x86-64 NASM Assembly program simulates basic ATM operations.
It starts with an initial balance of 1000 units and allows the user to:

-Check balance
-Deposit funds
-Withdraw funds (with insufficient funds check)
-Exit

### How to run

```bash
nasm -f elf64 atm.asm -o atm.o
gcc -no-pie atm.o -o atm
./atm

```

---

## Question 3: IoT Sensor Monitor (C + Python)  

Files: `iotmonitor.c`, `iot_plot.py`  
his project simulates IoT sensor readings for Temperature, Humidity, and Battery.
The C file (`iotmonitor.c`) is compiled as a Python extension module.
The Python script (`iot_plot.py`) uses that extension to fetch simulated readings every 2 seconds for 30 seconds and generates plots using `matplotlib`.

### How to run

```bash
# Compile the C extension
gcc -fPIC -shared -o iotmonitor.so iotmonitor.c $(python3-config --cflags --ldflags)

# Install matplotlib if needed
python3 -m pip install matplotlib

# Run the visualization
python3 iot_plot.py
```

Output:

The script simulates data for 30 seconds.

A file named `iot_results.png` will be created showing three subplots:

-Temperature (°C)
-Humidity (%)
-Battery (%)

---

## Question 4: Diary Manager with Encryption  

Files: `crypto.c`, `diary.c`  
This project is a command-line diary application that encrypts and decrypts diary entries using a shared library.
The shared library (`libcrypto.so`) implements simple symmetric encryption and decryption (Caesar cipher with key = 4).
The main program (`diary.c`) interacts with the user to add, list, and view entries.
Entries are stored encrypted in memory and decrypted only after password verification (`secret`).

### How to run

```bash
# Compile the shared library
gcc -fPIC -shared -o libcrypto.so crypto.c

# Compile the diary manager program
gcc diary.c -L. -lsimplecrypto -o diary

# Run the diary program
LD_LIBRARY_PATH=. ./diary
```

---

## Requirements

Ensure the following packages are installed:

```bash
sudo apt update
sudo apt install gcc nasm python3 python3-pip
python3 -m pip install matplotlib
```

---

### Summary

Question 1: Demonstrates file handling and system commands in C.

Question 2: Implements modular design and user I/O in Assembly.

Question 3: Integrates C and Python for IoT simulation and visualization.

Question 4: Uses shared libraries for encryption and modular programming.

Note: All programs are built and tested on Linux.
