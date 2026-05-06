#include <bits/stdc++.h>
using namespace std;

/**
 * OS Simulator Class
 * Simulates a simple operating system with a CPU, memory, and instruction execution
 * Features: Fetch-Execute cycle, instruction processing, I/O operations, registers
 */
class OS {
private:
    char M[100][4];          // Memory: 100 blocks of 4 bytes each (main storage)
    char IR[4], R[4];        // IR: Instruction Register (current instruction)
                             // R: General Purpose Register (4 bytes)
    int IC;                  // Instruction Counter: Points to next instruction in memory
    int SI;                  // Service Interrupt: 1=Read, 2=Write, 3=Halt
    bool C;                  // Condition Flag: Used for branch decisions (BT instruction)
    string buffer;           // Temporary buffer for I/O data

    bool stepMode = true;    // Step-by-step execution control flag

public:
    ifstream fin;            // Input file stream (job control cards and data)
    ofstream fout;           // Output file stream (program output)

    // Core OS Functions
    void INIT();             // Initialize memory and registers
    void LOAD();             // Load job cards and instructions from input
    void EXECUTE();          // Execute the CPU Fetch-Execute cycle
    void MOS();              // Master Operating System - process I/O interrupts
    void READ(int);          // Read input data into memory
    void WRITE(int);         // Write memory data to output
    int getAddress();        // Extract address operand from instruction

    // Display Functions for debugging
    void displayMemory();    // Show all memory contents
    void displayState();     // Show CPU state (IC, IR, R, C flags)
    void waitForStep();      // Wait for user input in step-by-step mode
};

/**
 * INIT: Initialize the OS state
 * Clears all memory to spaces and resets CPU registers
 */
void OS::INIT()
{
    // Fill all 100 memory blocks with blank spaces
    for(int i=0;i<100;i++)
    {
        for(int j=0;j<4;j++)
        {
            M[i][j]=' ';
        }
    }
    
    // Reset instruction counter to start of program
    IC = 0;
    
    // Clear condition flag
    C = false;
}

/**
 * getAddress: Extract memory address from instruction
 * Instructions format: XXAA where XX is opcode and AA is address
 * IR[2] and IR[3] are the 2-digit address in character form
 * Returns the integer value of the address`
 */
int OS::getAddress()
{
    // Convert character digits to integer (e.g., '0','5' -> 5)
    return (IR[2]-'0')*10 + (IR[3]-'0');
}

/**
 * displayMemory: Display entire memory contents
 * Shows all 100 memory blocks with their addresses
 * Highlights the current instruction location
 */
void OS::displayMemory()
{
    cout << "\n=========== MEMORY ===========\n";
    
    // Display each memory block
    for(int i=0;i<100;i++)
    {
        // Mark the current instruction location with arrow
        if(i == IC-1) cout << "--> ";  // Current instruction
        else cout << "    ";

        // Show memory address and contents
        cout << setw(2) << i << " : ";
        for(int j=0;j<4;j++)
        {
            cout << M[i][j];  // Print each byte
        }
        cout << endl;
    }
}

/**
 * displayState: Display current CPU state
 * Shows: Instruction Counter, Instruction Register, General Register, Condition Flag
 */
void OS::displayState()
{
    cout << "\n=========== CPU STATE ===========\n";
    
    // Show instruction counter (points to next instruction)
    cout << "IC: " << IC << endl;

    // Show current instruction register (4 bytes: opcode + address)
    cout << "IR: ";
    for(int i=0;i<4;i++) cout << IR[i];
    cout << endl;

    // Show general purpose register (4 bytes of data)
    cout << "R : ";
    for(int i=0;i<4;i++) cout << R[i];
    cout << endl;

    // Show condition flag (used by branch instructions)
    cout << "C : " << (C ? "TRUE" : "FALSE") << endl; 
}

/**
 * waitForStep: Pause execution and wait for user input
 * Allows stepping through execution one instruction at a time
 * Or run all remaining instructions at once
 */
void OS::waitForStep()
{
    // Skip waiting if running in continuous mode
    if(!stepMode) return;

    cout << "\nOptions:\n";
    cout << "1. Next Step\n";
    cout << "2. Run All\n";
    cout << "Choice: ";

    int ch;
    cin >> ch;
    cin.ignore();  // Clear input buffer

    // If user chooses option 2, disable step mode
    if(ch == 2)
    {
        stepMode = false;
    }
}

/**
 * MOS: Master Operating System
 * Handles system calls based on the SI (Service Interrupt) flag
 * SI=1: READ operation (input from file)
 * SI=2: WRITE operation (output to file)
 * SI=3: HALT operation (program termination)
 */
void OS::MOS()
{
    // Extract the memory address from current instruction
    int loc = getAddress();

    // Process interrupt based on SI value
    if(SI==1)
    {
        READ(loc);  // Read data from input file
    }
    else if(SI==2)
    {
        WRITE(loc);  // Write data to output file
    }
    else if(SI==3)
    {
        fout << "\n\nProgram Halted\n";  // Halt the program
    }
}

/**
 * READ: Read data from input file into memory
 * Each memory block holds 4 bytes
 * Data is loaded sequentially starting from address 'loc'
 */
void OS::READ(int loc)
{
    // Read one line from input file into buffer
    getline(fin, buffer);
    int k = 0;  // Byte counter within current memory block

    // Copy each character from buffer to memory
    for(int i=0;i<buffer.size();i++)
    {
        // Store character in current memory block
        M[loc][k++] = buffer[i];

        // Move to next memory block when current one is full (4 bytes)
        if(k==4)
        {
            loc++;  // Next memory address
            k=0;    // Reset byte counter
        }
    }
}

/**
 * WRITE: Write data from memory to output file
 * Writes 10 memory blocks (40 bytes total) starting from address 'loc'
 * This represents one unit of output data
 */
void OS::WRITE(int loc)
{
    // Write 10 consecutive memory blocks (10 * 4 = 40 bytes)
    for(int i=0;i<10;i++)
    {
        // Write all 4 bytes from each memory block
        for(int j=0;j<4;j++)
        {
            fout << M[loc+i][j];
        }
    }
    // Add newline after each output block
    fout << endl;
}

/**
 * EXECUTE: Main CPU execution loop
 * Implements the Fetch-Decode-Execute cycle
 * Continues until HALT instruction is encountered
 */
void OS::EXECUTE()
{
    while(true)
    {

        // ===== FETCH STAGE =====
        // Load 4-byte instruction from memory at current IC into IR
        for(int i=0;i<4;i++)
        {
            IR[i] = M[IC][i];
        }

        cout << "\n=====================================\n";
        cout << "Executing Instruction at IC = " << IC << endl;

        // Increment IC to point to next instruction
        IC++;

        // Display current CPU state and memory for debugging
        displayState();
        displayMemory();

        // Wait for user input in step-by-step mode
        waitForStep();

        // ===== DECODE STAGE =====
        // Extract the address operand (last 2 bytes of instruction)
        int loc = getAddress();

        // ===== EXECUTE STAGE =====
        // Process instruction based on opcode
        
        // GD (Get Data): Read from input file
        if(IR[0]=='G' && IR[1]=='D')
        {
            SI = 1;  // Set interrupt type
            MOS();   // Call I/O handler
        }
        // PD (Put Data): Write to output file
        else if(IR[0]=='P' && IR[1]=='D')
        {
            SI = 2;
            MOS();
        }
        // H (Halt): Stop execution
        else if(IR[0]=='H')
        {
            SI = 3;
            MOS();
            break;  // Exit execution loop
        }
        // LR (Load Register): Copy memory to register
        else if(IR[0]=='L' && IR[1]=='R')
        {
            for(int i=0;i<4;i++)
            {
                R[i] = M[loc][i];  // Load from memory[loc] to register
            }
        }
        // SR (Store Register): Copy register to memory
        else if(IR[0]=='S' && IR[1]=='R')
        {
            for(int i=0;i<4;i++)
            {
                M[loc][i] = R[i];  // Store from register to memory[loc]
            }
        }
        // CR (Compare Register): Compare register with memory
        else if(IR[0]=='C' && IR[1]=='R')
        {
            C = true;  // Assume equal
            // Compare all 4 bytes
            for(int i=0;i<4;i++)
            {
                if(R[i] != M[loc][i])
                {
                    C = false;  // Set false if any byte differs
                    break;
                }
            }
        }
        // BT (Branch on True): Jump if condition flag is true
        else if(IR[0]=='B' && IR[1]=='T')
        {
            if(C == true)
            {
                IC = loc;  // Jump to specified address
            }
        }
    }
}

/**
 * LOAD: Load job cards and program from input file
 * Job cards control flow: $AMJ (job start), $DTA (data start), $END (job end)
 * Program instructions are loaded into memory sequentially
 */
void OS::LOAD()
{
    string line;
    int m = 0;  // Current memory address for loading

    // Read input file line by line
    while(getline(fin, line))
    {

        // ===== JOB START CARD =====
        // $AMJ: Initialize new job
        if(line.substr(0,4) == "$AMJ")
        {
            INIT();  // Clear memory and reset registers
            m = 0;   // Start loading at memory address 0
        }
        // ===== DATA SECTION CARD =====
        // $DTA: Begin execution of loaded program
        else if(line.substr(0,4) == "$DTA")
        {
            EXECUTE();  // Start CPU execution cycle
        }
        // ===== JOB END CARD =====
        // $END: Mark end of job (skip processing)
        else if(line.substr(0,4) == "$END")
        {
            continue;  // Go to next input line
        }
        // ===== PROGRAM INSTRUCTIONS =====
        // Regular instructions - load into memory
        else
        {
            int k=0;  // Byte counter within current memory block

            // Copy each character of instruction line into memory
            for(int i=0;i<line.size();i++)
            {
                // Store character in current memory block
                M[m][k++] = line[i];

                // Move to next memory block when full (4 bytes)
                if(k==4)
                {
                    m++;  // Next memory address
                    k=0;  // Reset byte counter
                }
            }
            // Handle last partial block (if instruction length not multiple of 4)
            if(k!=0)
            {
                m++;  // Allocate next block for remaining bytes
            }
        }
    }
}

/**
 * Main: Entry point of OS Simulator
 * Opens input/output files and starts the job loader
 */
int main()
{
    // Create OS simulator instance
    OS os;

    // Open input file (contains job cards and program instructions)
    os.fin.open("input.txt");
    
    // Open output file (receives program output)
    os.fout.open("output.txt");

    // Check if input file opened successfully
    if(!os.fin)
    {
        cout << "Input file not found\n";
        return 0;
    }

    // Start loading and executing jobs
    os.LOAD();

    // Close files
    os.fin.close();
    os.fout.close();

    return 0;
}