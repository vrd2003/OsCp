# OS Simulator Project (OsCp)

This project is a simulation of a simple operating system (MOS - Master Operating System) that handles job loading, memory management, instruction execution, and interrupt handling. It is divided into two main phases.

## 📁 Project Structure

- `Phase1.cpp`: Basic OS simulation with sequential memory allocation and simple instruction set.
- `Phase2.cpp`: Advanced OS simulation with Paging, Virtual Memory, and comprehensive Error Handling.
- `input.txt`: Sample input for Phase 1.
- `input_phase2.txt`: Sample input for Phase 2.

---

## 🚀 Phase 1: Basic OS Simulation

Phase 1 focuses on the core Fetch-Decode-Execute cycle and basic Master Operating System functionality.

### Key Features
- **Memory**: 100 blocks, each containing 4 bytes (Total 400 bytes).
- **CPU Registers**:
  - `IR` (Instruction Register): Holds the current 4-byte instruction.
  - `R` (General Purpose Register): 4-byte register for data operations.
  - `IC` (Instruction Counter): Points to the next instruction address.
  - `C` (Condition Flag): Boolean flag for branching.
- **Service Interrupts (SI)**:
  - `SI=1`: READ (GD instruction)
  - `SI=2`: WRITE (PD instruction)
  - `SI=3`: HALT (H instruction)

### Instruction Set
| Opcode | Instruction | Description |
|--------|-------------|-------------|
| **GD** | Get Data | Reads 40 bytes from input file to memory starting at address AA. |
| **PD** | Put Data | Writes 40 bytes from memory starting at address AA to output file. |
| **H**  | Halt | Terminates the program execution. |
| **LR** | Load Register | Copies 4 bytes from memory address AA to Register R. |
| **SR** | Store Register | Copies 4 bytes from Register R to memory address AA. |
| **CR** | Compare | Compares Register R with memory at AA; sets C=True if equal. |
| **BT** | Branch True | If C=True, jumps to instruction at memory address AA. |

---

## 🛠️ Phase 2: Advanced OS with Paging

Phase 2 introduces complexity by implementing Paging, Virtual-to-Physical Address Mapping, and a robust Interrupt System.

### Key Features
- **Paging System**: Uses a Page Table to map Virtual Addresses (VA) to Real Addresses (RA).
- **Memory**: Expanded to 300 blocks.
- **PCB (Process Control Block)**: Tracks Job ID, Time Limit (TTL), Line Limit (TLL), and current usage (TTC, LLC).
- **Interrupt System**:
  - **SI (Service Interrupt)**: I/O and Halt requests.
  - **PI (Program Interrupt)**: Operation Code Error (1), Operand Error (2), Page Fault (3).
  - **TI (Timer Interrupt)**: Time Limit Exceeded (2).

### Error Management (EM Codes)
| Code | Error Type | Description |
|------|------------|-------------|
| **0** | No Error | Successful termination. |
| **1** | Out of Data | Input file ended unexpectedly. |
| **2** | Line Limit Exceeded | Program exceeded its TLL. |
| **3** | Time Limit Exceeded | Program exceeded its TTL. |
| **4** | Opcode Error | Invalid instruction encountered. |
| **5** | Operand Error | Invalid memory address access. |
| **6** | Invalid Page Fault | Page fault occurred in an invalid context. |

---

---

## 🔨 How to Run

1. **Compile**:
   ```bash
   g++ Phase1.cpp -o Phase1
   g++ Phase2.cpp -o Phase2
   ```

2. **Execute**:
   - For Phase 1: `./Phase1` (Ensure `input.txt` is present)
   - For Phase 2: `./Phase2` (Ensure `input_phase2.txt` is present)

---

## 📝 Authors
Developed as part of the Operating Systems course project.
