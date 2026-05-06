#include <bits/stdc++.h>
using namespace std;

/*
=========================================================
                PHASE 2 OS SIMULATOR
=========================================================
*/

class OS{
private:

    /* ================= MEMORY ================= */
    char M[300][4];          // Physical Memory: 300 blocks of 4 bytes each

    /* ================= CPU REGISTERS ================= */
    char IR[4];              // Instruction Register: Holds the current 4-byte instruction
    char R[4];               // General Purpose Register: 4-byte register for data
    int IC;                  // Instruction Counter: Points to the next virtual address
    bool C;                  // Condition Flag: Used for branch (BT) instructions

    /* ================= INTERRUPTS ================= */
    int SI;                  // Service Interrupt: 1=Read, 2=Write, 3=Halt
    int PI;                  // Program Interrupt: 1=Opcode Error, 2=Operand Error, 3=Page Fault
    int TI;                  // Timer Interrupt: 2=Time Limit Exceeded

    /* ================= PAGING ================= */
    int PTR;                 // Page Table Register: Points to the start of the Page Table in memory
    vector<int> allocatedFrames; // List of physical frames currently in use

    /* ================= PCB (Process Control Block) ================= */
    struct PCB{
        char JID[4];         // Job ID
        int TTL;             // Total Time Limit (Max instructions)
        int TLL;             // Total Line Limit (Max output lines)
        int TTC;             // Total Time Counter (Current instructions executed)
        int LLC;             // Line Limit Counter (Current lines written)
    } pcb;

    /* ================= CONTROL FLAGS ================= */
    bool terminate;          // Flag to stop program execution
    bool stepMode;           // Flag for step-by-step execution debugging
    string buffer;           // Buffer for I/O operations

public:

    ifstream fin;
    ofstream fout;

    void INIT();
    void LOAD();
    void EXECUTE();
    void MOS();

    void READ(int);
    void WRITE(int);

    void TERMINATE(int);

    int Allocate();
    int AddressMap(int);
    int getOperandAddress();

    void displayPCB();
    void displayCPU();
    void displayMemory();
    void displayPageTable();

    void waitForStep();
};

/*
=========================================================
                    INITIALIZATION
=========================================================
*/

void OS::INIT(){

    for(int i=0;i<300;i++){

        for(int j=0;j<4;j++){

            M[i][j]=' ';
        }
    }

    for(int i=0;i<4;i++){

        IR[i]=' ';
        R[i]=' ';
    }

    IC=0;

    C=false;

    SI=0;
    PI=0;
    TI=0;

    PTR=0;

    pcb.TTL=0;
    pcb.TLL=0;

    pcb.TTC=0;
    pcb.LLC=0;

    terminate=false;

    stepMode=true;

    allocatedFrames.clear();
}

/*
=========================================================
                    FRAME ALLOCATION
=========================================================
*/

/**
 * Allocate: Randomly finds a free frame in memory
 * Ensures no duplicate frames are allocated to the same job.
 * @return The index of the newly allocated frame.
 */
int OS::Allocate(){
    // Max 30 frames available (300 blocks / 10 blocks per page)
    if(allocatedFrames.size()>=30){
        cout<<"\nMEMORY FULL\n";
        exit(0);
    }

    while(true){
        int frame=rand()%30;
        bool found=false;

        // Check if frame is already allocated
        for(int x : allocatedFrames){
            if(x==frame){
                found=true;
                break;
            }
        }

        if(!found){
            allocatedFrames.push_back(frame);
            return frame;
        }
    }
}

/*
=========================================================
                OPERAND ADDRESS
=========================================================
*/

int OS::getOperandAddress(){

    if(IR[2]<'0' || IR[2]>'9' ||
       IR[3]<'0' || IR[3]>'9'){

        return -1;
    }

    return (IR[2]-'0')*10 + (IR[3]-'0');
}

/*
=========================================================
                    ADDRESS MAP
=========================================================
*/

/**
 * AddressMap: Converts a Virtual Address (VA) to a Real Address (RA)
 * Uses the Page Table pointed to by PTR.
 * @param VA The virtual address to translate.
 * @return The physical (real) address, or -1 if an error occurs.
 */
int OS::AddressMap(int VA){
    // Address must be within 0-99 (Virtual address space)
    if(VA<0 || VA>99){
        PI=2; // Operand Error
        return -1;
    }

    // Find the Page Table Entry for the given VA
    int PTE=PTR+(VA/10);

    // Check if the page is loaded in memory
    if(M[PTE][0]=='*'){
        PI=3; // Page Fault
        return -1;
    }

    // Validate the frame number in the PTE
    if(M[PTE][2]<'0' || M[PTE][2]>'9' ||
       M[PTE][3]<'0' || M[PTE][3]>'9'){
        PI=3; // Page Fault (invalid entry)
        return -1;
    }

    // Calculate Real Address: (Frame # * 10) + offset
    int frame=(M[PTE][2]-'0')*10 +
              (M[PTE][3]-'0');

    int RA=frame*10+(VA%10);

    cout<<"\n=====================================\n";
    cout<<"ADDRESS MAPPING\n";
    cout<<"VA  : "<<VA<<endl;
    cout<<"PTE : "<<PTE<<endl;
    cout<<"RA  : "<<RA<<endl;
    cout<<"=====================================\n";

    return RA;
}

/*
=========================================================
                    PCB DISPLAY
=========================================================
*/

void OS::displayPCB(){

    cout<<"\n";
    cout<<"=========================================\n";
    cout<<"|        PROCESS CONTROL BLOCK          |\n";
    cout<<"=========================================\n";

    cout<<left;

    cout<<"| "<<setw(15)<<"JOB ID"<<"| ";

    for(int i=0;i<4;i++){
        cout<<pcb.JID[i];
    }

    cout<<setw(17)<<" "<<"|\n";

    cout<<"-----------------------------------------\n";

    cout<<"| "<<setw(15)<<"TTL"<<"| "<<setw(20)<<pcb.TTL<<"|\n";
    cout<<"| "<<setw(15)<<"TLL"<<"| "<<setw(20)<<pcb.TLL<<"|\n";
    cout<<"| "<<setw(15)<<"TTC"<<"| "<<setw(20)<<pcb.TTC<<"|\n";
    cout<<"| "<<setw(15)<<"LLC"<<"| "<<setw(20)<<pcb.LLC<<"|\n";

    cout<<"=========================================\n";
}

/*
=========================================================
                    CPU DISPLAY
=========================================================
*/

void OS::displayCPU(){

    cout<<"\n=========== CPU STATE ===========\n";

    cout<<"IC : "<<IC<<endl;

    cout<<"IR : ";

    for(int i=0;i<4;i++){
        cout<<IR[i];
    }

    cout<<endl;

    cout<<"R  : ";

    for(int i=0;i<4;i++){
        cout<<R[i];
    }

    cout<<endl;

    cout<<"C  : ";

    if(C)
        cout<<"TRUE\n";
    else
        cout<<"FALSE\n";

    cout<<"SI : "<<SI<<endl;
    cout<<"PI : "<<PI<<endl;
    cout<<"TI : "<<TI<<endl;

    cout<<"PTR: "<<PTR<<endl;

    cout<<"=================================\n";
}

/*
=========================================================
                PAGE TABLE DISPLAY
=========================================================
*/

void OS::displayPageTable(){

    cout<<"\n=========== PAGE TABLE ===========\n";

    cout<<"PTR : "<<PTR<<endl;

    cout<<"\nPTE\tFRAME\n";

    for(int i=0;i<10;i++){

        int PTE=PTR+i;

        cout<<PTE<<"\t";

        if(M[PTE][0]=='*'){
            cout<<"----";
        }
        else{
            cout<<M[PTE][2]<<M[PTE][3];
        }

        cout<<endl;
    }

    cout<<"==================================\n";
}

/*
=========================================================
                    MEMORY DISPLAY
=========================================================
*/

void OS::displayMemory(){

    cout<<"\n================ MEMORY =================\n";

    for(int i=0;i<300;i++){

        if(i%10==0){

            cout<<"\n-----------------------------------------\n";
            cout<<"FRAME : "<<setw(2)<<i/10<<endl;
            cout<<"-----------------------------------------\n";
        }

        cout<<"M["<<setw(3)<<i<<"] : ";

        for(int j=0;j<4;j++){
            cout<<"|"<<M[i][j];
        }

        cout<<"|\n";
    }

    cout<<"\n=========================================\n";
}

/*
=========================================================
                    STEP MODE
=========================================================
*/

void OS::waitForStep(){

    if(!stepMode){
        return;
    }

    cout<<"\n1. Next Step\n";
    cout<<"2. Run All\n";

    cout<<"Choice : ";

    int ch;

    cin>>ch;

    cin.ignore();

    if(ch==2){
        stepMode=false;
    }
}

/*
=========================================================
                        MOS
=========================================================
*/

/**
 * MOS: Master Operating System
 * Handles interrupts and system calls.
 * TI (Timer Interrupt): 0=No error, 2=Time limit exceeded
 * PI (Program Interrupt): 1=Opcode error, 2=Operand error, 3=Page fault
 * SI (Service Interrupt): 1=Read, 2=Write, 3=Halt
 */
void OS::MOS(){

    cout<<"\n=========== MOS ===========\n";
    cout<<"SI : "<<SI<<endl;
    cout<<"PI : "<<PI<<endl;
    cout<<"TI : "<<TI<<endl;
    cout<<"===========================\n";

    // Scenario: No Timer Interrupt
    if(TI==0){
        if(PI==1) TERMINATE(4);      // Opcode Error
        else if(PI==2) TERMINATE(5); // Operand Error
        else if(PI==3){
            // Valid Page Fault: Occurs during GD or SR (loading/storing data)
            if((IR[0]=='G' && IR[1]=='D') ||
               (IR[0]=='S' && IR[1]=='R')){
                cout<<"\nVALID PAGE FAULT\n";
                int frame=Allocate();
                int page=getOperandAddress()/10;
                
                // Update Page Table Entry (PTE)
                M[PTR+page][0]='1';          // Presence bit
                M[PTR+page][1]=' ';
                M[PTR+page][2]=frame/10+'0'; // Frame tens digit
                M[PTR+page][3]=frame%10+'0'; // Frame units digit
                PI=0;
                IC--; // Re-execute the instruction after loading the page
            }
            else{
                // Invalid Page Fault: Occurs during instruction fetch or other cases
                cout<<"\nINVALID PAGE FAULT\n";
                TERMINATE(6);
            }
        }
        else if(SI==3) TERMINATE(0);  // Normal Halt
    }
    // Scenario: Timer Interrupt (Time Limit Exceeded)
    else if(TI==2){
        if(SI==2) WRITE(getOperandAddress()); // Perform last write before termination
        TERMINATE(3);
    }

    // Reset interrupt flags
    SI=0;
    PI=0;
    TI=0;
}

/*
=========================================================
                        READ
=========================================================
*/

/**
 * READ: Reads a line of data from input file into physical memory
 * @param VA The virtual address where data should be stored.
 */
void OS::READ(int VA){

    int RA=AddressMap(VA); // Translate VA to RA

    if(PI!=0) return; // Stop if translation fails (e.g. page fault)

    // Check for end of file or end of data marker
    if(!getline(fin,buffer)){
        TERMINATE(1); // Out of Data
        return;
    }
    if(buffer.substr(0,4)=="$END"){
        TERMINATE(1); // Out of Data
        return;
    }

    int k=0;
    // Load buffer characters into sequential memory blocks
    for(int i=0;i<buffer.size();i++){
        M[RA][k++]=buffer[i];
        if(k==4){
            RA++; // Move to next memory block
            k=0;
        }
    }
}

/*
=========================================================
                        WRITE
=========================================================
*/

void OS::WRITE(int VA){

    pcb.LLC++;

    if(pcb.LLC > pcb.TLL){

        TERMINATE(2);
        return;
    }

    int RA=AddressMap(VA);

    if(PI!=0){
        return;
    }

    int row=RA;

    for(int i=0;i<10;i++){

        for(int j=0;j<4;j++){

            fout<<M[row][j];
        }

        row++;
    }

    fout<<endl;
}

/*
=========================================================
                    TERMINATE
=========================================================
*/

/**
 * TERMINATE: Handles program termination and prints error messages
 * @param EM Error Message code (0-6).
 */
void OS::TERMINATE(int EM){

    terminate=true;

    cout<<"\n";
    cout<<"=========================================\n";
    cout<<"           PROGRAM TERMINATED            \n";
    cout<<"=========================================\n";

    cout<<"EM : "<<EM<<endl;
    cout<<"ERROR : ";

    // Display human-readable error based on EM code
    switch(EM){
        case 0: cout<<"NO ERROR"; break;
        case 1: cout<<"OUT OF DATA"; break;
        case 2: cout<<"LINE LIMIT EXCEEDED"; break;
        case 3: cout<<"TIME LIMIT EXCEEDED"; break;
        case 4: cout<<"OPERATION CODE ERROR"; break;
        case 5: cout<<"OPERAND ERROR"; break;
        case 6: cout<<"INVALID PAGE FAULT"; break;
    }
    cout<<endl;

    cout<<"\n=========== PCB STATE ===========\n";

    cout<<"TTL : "<<pcb.TTL<<endl;
    cout<<"TLL : "<<pcb.TLL<<endl;

    cout<<"TTC : "<<pcb.TTC<<endl;
    cout<<"LLC : "<<pcb.LLC<<endl;

    cout<<"=================================\n";

    fout<<"\n=========================================\n";
    fout<<"PROGRAM TERMINATED\n";
    fout<<"=========================================\n";

    fout<<"EM : "<<EM<<endl;

    fout<<"ERROR : ";

    switch(EM){

        case 0:
            fout<<"NO ERROR";
            break;

        case 1:
            fout<<"OUT OF DATA";
            break;

        case 2:
            fout<<"LINE LIMIT EXCEEDED";
            break;

        case 3:
            fout<<"TIME LIMIT EXCEEDED";
            break;

        case 4:
            fout<<"OPERATION CODE ERROR";
            break;

        case 5:
            fout<<"OPERAND ERROR";
            break;

        case 6:
            fout<<"INVALID PAGE FAULT";
            break;
    }

    fout<<endl;

    fout<<"\nTTL : "<<pcb.TTL;
    fout<<"\nTLL : "<<pcb.TLL;

    fout<<"\nTTC : "<<pcb.TTC;
    fout<<"\nLLC : "<<pcb.LLC;

    fout<<"\n=========================================\n";
}

/*
=========================================================
                    EXECUTION
=========================================================
*/

void OS::EXECUTE(){

    while(!terminate){

        int RA=AddressMap(IC);

        if(PI!=0){

            MOS();

            if(terminate){
                break;
            }

            continue;
        }

        for(int i=0;i<4;i++){
            IR[i]=M[RA][i];
        }

        cout<<"\n=====================================\n";
        cout<<"Executing Instruction at IC = "<<IC<<endl;

        IC++;

        displayPCB();
        displayCPU();
        displayPageTable();
        displayMemory();

        waitForStep();

        string opcode="";

        opcode+=IR[0];
        opcode+=IR[1];

        if(opcode!="GD" &&
           opcode!="PD" &&
           opcode!="LR" &&
           opcode!="SR" &&
           opcode!="CR" &&
           opcode!="BT" &&
           IR[0]!='H'){

            PI=1;

            MOS();

            continue;
        }

        int VA=getOperandAddress();

        if(IR[0]!='H'){

            if(VA<0 || VA>99){

                PI=2;

                MOS();

                continue;
            }
        }

        /*
        =========================================
                    GD
        =========================================
        */

        if(IR[0]=='G' && IR[1]=='D'){

            READ(VA);

            if(PI!=0){

                MOS();

                if(terminate){
                    break;
                }

                continue;
            }
        }

        /*
        =========================================
                    PD
        =========================================
        */

        else if(IR[0]=='P' && IR[1]=='D'){

            WRITE(VA);

            if(PI!=0){

                MOS();

                if(terminate){
                    break;
                }

                continue;
            }
        }

        /*
        =========================================
                    H
        =========================================
        */

        else if(IR[0]=='H' &&
                IR[1]==' ' &&
                IR[2]==' ' &&
                IR[3]==' '){

            SI=3;

            MOS();

            break;
        }

        /*
        =========================================
                    LR
        =========================================
        */

        else if(IR[0]=='L' && IR[1]=='R'){

            int RA=AddressMap(VA);

            if(PI!=0){

                MOS();
                continue;
            }

            for(int i=0;i<4;i++){

                R[i]=M[RA][i];
            }
        }

        /*
        =========================================
                    SR
        =========================================
        */

        else if(IR[0]=='S' && IR[1]=='R'){

            int RA=AddressMap(VA);

            if(PI!=0){

                MOS();

                if(terminate){
                    break;
                }

                continue;
            }

            for(int i=0;i<4;i++){

                M[RA][i]=R[i];
            }
        }

        /*
        =========================================
                    CR
        =========================================
        */

        else if(IR[0]=='C' && IR[1]=='R'){

            int RA=AddressMap(VA);

            if(PI!=0){

                MOS();
                continue;
            }

            C=true;

            for(int i=0;i<4;i++){

                if(R[i]!=M[RA][i]){

                    C=false;
                    break;
                }
            }
        }

        /*
        =========================================
                    BT
        =========================================
        */

        else if(IR[0]=='B' && IR[1]=='T'){

            if(C){

                IC=VA;
            }
        }

        pcb.TTC++;

        if(pcb.TTC > pcb.TTL){

            TI=2;

            MOS();

            break;
        }
    }
}

/*
=========================================================
                        LOAD
=========================================================
*/

void OS::LOAD(){

    string line;

    while(getline(fin,line)){

        if(line.substr(0,4)=="$AMJ"){

            INIT();

            pcb.JID[0]=line[4];
            pcb.JID[1]=line[5];
            pcb.JID[2]=line[6];
            pcb.JID[3]=line[7];

            pcb.TTL=(line[8]-'0')*1000 +
                    (line[9]-'0')*100 +
                    (line[10]-'0')*10 +
                    (line[11]-'0');

            pcb.TLL=(line[12]-'0')*1000 +
                    (line[13]-'0')*100 +
                    (line[14]-'0')*10 +
                    (line[15]-'0');

            cout<<"\n=========== JOB LOADED ===========\n";

            cout<<"JOB ID : ";

            for(int i=0;i<4;i++){
                cout<<pcb.JID[i];
            }

            cout<<endl;

            cout<<"TTL : "<<pcb.TTL<<endl;
            cout<<"TLL : "<<pcb.TLL<<endl;

            PTR=Allocate()*10;

            for(int i=0;i<10;i++){

                M[PTR+i][0]='*';
            }

            int VA=0;

            while(getline(fin,line)){

                if(line.substr(0,4)=="$DTA"){
                    break;
                }

                int frame=Allocate();

                M[PTR+VA/10][0]='1';
                M[PTR+VA/10][1]=' ';
                M[PTR+VA/10][2]=frame/10+'0';
                M[PTR+VA/10][3]=frame%10+'0';

                int RA=frame*10;

                for(int i=0;i<line.size();i+=4){

                    string instruction=line.substr(i,4);

                    while(instruction.size()<4){
                        instruction+=' ';
                    }

                    for(int j=0;j<4;j++){

                        M[RA][j]=instruction[j];
                    }

                    RA++;
                }

                VA+=10;
            }

            EXECUTE();
        }
    }
}

/*
=========================================================
                        MAIN
=========================================================
*/

int main(){

    srand(time(0));

    OS os;

    os.fin.open("input_phase2.txt");
    os.fout.open("output_phase2.txt");

    if(!os.fin){

        cout<<"Input file not found\n";

        return 0;
    }

    os.LOAD();

    os.fin.close();
    os.fout.close();

    return 0;
}