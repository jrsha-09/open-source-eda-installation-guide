# Open-Source EDA Tools Installation Guide (Ubuntu / WSL2)

Step-by-step documentation for installing open-source Electronic Design Automation (EDA) tools for RTL design, simulation, synthesis, analog schematic/layout, physical design, and RTL-to-GDSII flows using the [EDA-Tools-Installer](https://github.com/mukulkumar011/EDA-Tools-Installer) repository (NIELIT / SoCTeamup lab manual).

---

## ⚠️ Important Personal Notes Before You Start

1. **Free Disk Space (100 GB Minimum):** Make sure you have **at least 100 GB of free disk space** before starting. Running out of space midway can break the build and leave broken packages.
2. **Clean Environment (No Pre-existing Tool Conflicts):** Do **not** have previous or partial installations of these tools (even a single tool such as **Verilator** or **GTKWave**) already installed on your PC before running the shell scripts. Conflicting pre-installed versions can prevent the scripts from executing properly.
3. **Do Not Interrupt:** The build and download process takes significant time depending on your internet speed and CPU—avoid interrupting the scripts midway.

---

## Minimum System Requirements

| Component | Minimum Requirement |
| :--- | :--- |
| **Operating System** | Ubuntu 22.04 LTS / Ubuntu 24.04 LTS / WSL2 |
| **Processor** | Intel Core i5 / AMD Ryzen 5 or higher |
| **RAM** | Minimum 8 GB (16 GB Recommended) |
| **Storage** | At least **100 GB** free disk space |
| **Internet** | Stable broadband connection |
| **Virtualization** | WSL2 or VirtualBox support (if using Windows) |
| **Python** | Python 3.10 or higher |
| **Docker** | Latest stable Docker version |

---

## Tools Covered

- **Yosys** – RTL synthesis
- **Verilator** – Fast Verilog/SystemVerilog simulation
- **Icarus Verilog** – Verilog simulation
- **GTKWave** – Waveform viewer
- **Magic** – Layout editor
- **KLayout** – GDS viewer and editor
- **OpenROAD** – Physical design automation
- **OpenLane** – RTL-to-GDSII flow
- **Netgen** – LVS verification
- **Ngspice** – Circuit simulation
- **Xschem** – Schematic capture
- **OpenSTA** – Static Timing Analysis
- **RISC-V Toolchain** – Installed as part of the digital flow script

---
## Installation Procedure

### Step 1: Update System
```bash
sudo apt update && sudo apt upgrade -y
```

### Step 2: Install `dos2unix` and `git`
```bash
sudo apt-get install -y dos2unix git
```

### Step 3: Clone the Installer Repository
```bash
git clone [https://github.com/mukulkumar011/EDA-Tools-Installer.git](https://github.com/mukulkumar011/EDA-Tools-Installer.git)
```

### Step 4: Move into the Repository Directory
```bash
cd EDA-Tools-Installer
ls
```
You should see: `README.md`, `installfinalv2.sh`, `openlaneinstall.sh`, and `pdk.sh`.

### Step 5: Make Scripts Executable & Convert Line Endings
```bash
sudo chmod +x *.sh
sudo dos2unix *.sh
```
### Step 6: Run the Installer Scripts (In Order)

#### 1. OpenLane Environment
```bash
./openlaneinstall.sh
```
**Installs:**
1. Docker
2. OpenLane
3. SKY130 PDK Support
4. OpenLane Launcher Command

> **Important:** After this script finishes, **log out and log back in** (so Docker group permissions take effect). You can later launch it using `openlane`.

#### 2. Analog Design Environment
```bash
./pdk.sh
```
**Installs:**
1. Ngspice
2. Xschem
3. Magic VLSI
4. Netgen
5. OpenPDKs (SKY130)

#### 3. Digital RTL-to-GDSII Flow Tools
```bash
./installfinalv2.sh
```
**Installs:**
1. Yosys
2. Verilator
3. GTKWave
4. OpenROAD
5. OpenSTA
6. KLayout
7. RISC-V Toolchain
8. Icarus Verilog

---

## Credits
Based on the **Installation of Open-Source EDA Tools** lab manual by **NIELIT CoE Noida / SoCTeamup** (scripts authored by Mukul Kumar).
