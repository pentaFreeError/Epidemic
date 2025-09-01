# Epidemic Simulation

## About

This project simulates an epidemic in a city divided into zones, populated by inhabitants with specific roles. The simulation is written in **C**, and various programs communicate with each other to model and manage the epidemic’s progression.  
Additionally, there is a **graphical interface** built in **Python** (using **tkinter** and **matplotlib**) to visualize the ongoing spread and evolution of the epidemic in real time.

---

## Project Structure

- **bin/**  
  Contains the compiled executables, such as:
  - `manager`  
  - `citizen_manager`  
  - `timer`  
  - `press_agency`  
  - `epidemic_sim`

- **build/**  
  Stores all the `.o` (object) files generated during compilation.

- **include/**  
  Holds the header files (`.h`) required by the C source files.

- **src/**  
  Contains the C source files for each program in the simulation.

- **test/**  
  Contains test files.

- **ui/**  
  Includes Python UI files that handle the `tkinter` interface.

---

### Programs

1. **`./bin/manager`**  
   Main program that orchestrates the simulation. By using this program, you do not need to manually start each of the other programs.

2. **`./bin/citizen_manager`**  
   Manages the citizens in the simulation (their creation, roles, movements, etc.).

3. **`./bin/timer`**  
   Notifies `epidemic_sim` when a round/turn has ended. It takes a parameter between `1` and `5` representing the duration of a turn in seconds.  
   > **Tip**: If your computer is not very powerful, using `3` or `4` seconds might be preferable to allow the citizens’ movements to render properly in the GUI.

4. **`./bin/press_agency`**  
   Prints real-time news and statistics (e.g., number of deaths) to `stdout`. The GUI also provides graphical stats in real time.

5. **`./bin/epidemic_sim`**  
   Manages the end of life for other programs, initializes city data, monitors the city’s state, and handles the simulation logic.

---

## Dependencies

To build and run this project, you need:

- **GCC**
- **Python 3** (for the graphical interface)
- **make**
- **python3-tkinter** (for the tkinter GUI)
- **python3-matplotlib** (for the graphical charts)

---

## Building & Running (Detailed with Examples and Images)

Below is an example using a fresh Ubuntu/Debian-based system. For other distributions (e.g., Arch with `pacman`), adapt the commands accordingly.

1. **Install Python 3 (or update it if you already have it):**

   ~~~~bash
   sudo apt update
   sudo apt install python3
   ~~~~

   ![Installation Python](doc/readme/python3.png)

2. **Install/Update Make (if needed):**

   ~~~~bash
   sudo apt update
   sudo apt install make
   ~~~~

   ![Make command](doc/readme/make.png)  
   ![Make installation](doc/readme/make_ok.png)

3. **Install/Update GCC (if needed):**

   ~~~~bash
   sudo apt update
   sudo apt install gcc
   ~~~~

   ![GCC command](doc/readme/gcc.png)  
   ![GCC OK](doc/readme/gcc_ok.png)

4. **Compile the project with `make`:**

   ~~~~bash
   make
   ~~~~

   Once compiled, you can run the simulation. By default, the simulation writes to `evolution.json` at the end of each turn, and `press_agency` prints results to the standard output.

   ~~~~bash
   ./bin/manager
   ~~~~

   If tkinter is missing, you might see an error similar to:
   ![tkinter error](doc/readme/tkinter.png)

   **Install/Update tkinter**:

   ~~~~bash
   sudo apt update
   sudo apt install python3-tk
   ~~~~

   ![tkinter install](doc/readme/tkinter_ok_1.png)

5. **If you encounter a Matplotlib error**, install or update `matplotlib`:

   ~~~~bash
   sudo apt update
   sudo apt install python3-matplotlib
   ~~~~

   *(Alternatively, you can try `pip3 install matplotlib` if the apt package is not available or causes issues.)*

   ![matplotlib error](doc/readme/matplotlib.png)  
   ![matplotlib install](doc/readme/matplotlib_ok.png)

6. **Run the Manager program** again:

   ~~~~bash
   ./bin/manager
   ~~~~

---


## Quick Build & Run

For a quick setup on Debian/Ubuntu:

~~~~bash
sudo apt update
sudo apt install python3 python3-tk python3-matplotlib make gcc
~~~~

Then:

~~~~bash
make
./bin/manager
~~~~

---

## Usage

To change the duration of each turn (from 1 to 5 seconds), modify the macro:  
`#define SLEEP_DURATION "3"`  
in the file `include/epidemic_sim/epidemic_sim.h`.

Once the simulation starts, a graphical interface with **two main sections** appears:

1. **Grid View**  
   Shows an animated layout of the city and citizens moving around in real time.

2. **Graph View**  
   Displays real-time graphs updating with data such as infection rates, deaths, etc.

Meanwhile, the **`press_agency`** program outputs ongoing information to the standard output (terminal).

![Result 1](doc/readme/result_1.png)  
![Result 2](doc/readme/image.png)

---

## Documentation

To generate the documentation, run the following command:

~~~~bash
make docs
~~~~

This will create a **`doc/html`** folder containing an index.html file.

---

## Tests

To run the tests:

~~~~bash
make test
./bin/test
~~~~

---

## Clean

To remove build artifacts (object files, executables, and `evolution.json`):

~~~~bash
make clean
~~~~

To remove the documentation, run the following command:

~~~~bash
make clean_docs
~~~~

---

## Author

- **Kalash Abdulaziz**  
  _abdulaziz.kalash@ecole.ensicaen.fr_

---

## License

This project is licensed under the **GNU General Public License v3.0**.  
A copy of the license is available in the **LICENSE** file in the root directory of this project.
