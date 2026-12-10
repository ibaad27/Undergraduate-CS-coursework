/********************************************************************
CSCI 480 - Programming Assignment 4 - Spring 2026
Programmer: Syed Mohammed Ibaad Ul Haq
Section: 1
Date Due: 3/27/2026

Purpose:
This program simulates CPU scheduling for processes with CPU, input,
and output bursts. It supports FCFS scheduling and will later support
Round Robin scheduling for extra credit.
*********************************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>
#include <cstdlib>

using namespace std;

const int MAX_TIME = 500;
const int IN_USE = 5;
const int HOW_OFTEN = 25;
struct Burst
{
    char type;
    int length;
};

struct Process
{
    string name;
    int pid;
    int arrivalTime;
    vector<Burst> history;

    int sub = 0;

    int cpuTimer = 0;
    int inputTimer = 0;
    int outputTimer = 0;

    int cpuTotal = 0;
    int inputTotal = 0;
    int outputTotal = 0;

    int cpuCount = 0;
    int inputCount = 0;
    int outputCount = 0;

    int startTime = -1;
    int endTime = -1;
    int waitTime = 0;
};

deque<Process*> entryQueue;
deque<Process*> readyQueue;
deque<Process*> inputQueue;
deque<Process*> outputQueue;
vector<Process*> allProcesses;
vector<Process*> terminatedProcesses;

Process *active = NULL;
Process *iActive = NULL;
Process *oActive = NULL;

int timerValue = 0;
int idleTime = 0;
bool idleMessagePrinted = false;

bool useRoundRobin = false;
int quantumValue = 5;
int quantumTimer = 0;

bool readInputFile(const string& filename);
void runSimulation();
void loadArrivedProcesses();
void loadActive();
void loadInputActive();
void loadOutputActive();
void processActive();
void processInputActive();
void processOutputActive();
void updateWaitingTimes();
void terminateProcess(Process *p);
bool done();
int countInUse();
void printQueue(const deque<Process*>& q);
void printStatus();
void printFinalSummary();
void cleanup();

/***************************************************************
function: main

use:      entry point of the program. checks command line
          arguments, reads the input file, runs the cpu
          scheduling simulation, and cleans up memory.

arguments: 1. argc - number of command line arguments
           2. argv - array of command line argument strings

returns:  0 on success, 1 on error
***************************************************************/
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "Usage: " << argv[0] << " <input_file> [quantum]\n";
        return 1;
    }

    string filename = argv[1];

if (argc >= 3)
{
    useRoundRobin = true;
    quantumValue = atoi(argv[2]);

    if (quantumValue <= 0)
    {
        cerr << "Quantum must be a positive integer.\n";
        return 1;
    }
}

    if (!readInputFile(filename))
    {
        cerr << "Error: could not read input file.\n";
        return 1;
    }

    runSimulation();
    cleanup();

    return 0;
}

/***************************************************************
function: readInputFile

use:      reads the process data from the input file. creates
          each process, stores its bursts, and places it in
          the entry queue.

arguments: 1. filename - name of the input file to read

returns:  true if the file is read, false on error
***************************************************************/
bool readInputFile(const string& filename)
{
    ifstream in(filename.c_str());

    if (!in)
    {
        perror("open input file");
        return false;
    }

    int nextPid = 101;

    while (true)
    {
        string processName;
        int arrival;

        in >> processName >> arrival;

        if (!in)
        {
            break;
        }

        if (processName == "STOPHERE")
        {
            break;
        }

        Process *p = new Process;
        p->name = processName;
        p->arrivalTime = arrival;
        p->pid = nextPid++;

        for (int i = 0; i < 10; i++)
        {
            char type;
            int length;
            in >> type >> length;
            p->history.push_back({type, length});
        }

        entryQueue.push_back(p);
        allProcesses.push_back(p);
    }

    return true;
}

/***************************************************************
function: runSimulation

use:      runs the cpu scheduling simulation. it loads
          processes, updates the cpu and i/o devices,
          tracks idle time, and prints the final summary.

arguments: none

returns:  nothing
***************************************************************/
void runSimulation()
{
    cout << "Simulation of CPU Scheduling\n\n";

    loadArrivedProcesses();

    timerValue = 0;

    while (timerValue != MAX_TIME && !done())
    {
        if (timerValue % HOW_OFTEN == 0)
        {
            printStatus();
        }

        loadActive();
        loadInputActive();
        loadOutputActive();

        
        updateWaitingTimes();

        if (active == NULL)
        {
            idleTime++;
            if (!idleMessagePrinted)
            {
                cout << "\nAt time " << timerValue
                     << ", Active is 0, so we have idle time for a while\n\n";
                idleMessagePrinted = true;
            }
        }
        else
        {
            idleMessagePrinted = false;
        }

        Process *oldActive = active;

        processActive();

        
        processInputActive();

        if (oActive != oldActive)
        {
            processOutputActive();
        }

        timerValue++;
    }

    printFinalSummary();
}

/***************************************************************
function: done

use:      checks whether the whole simulation is finished.
          it returns true only when all queues are empty and
          no process is active.

arguments: none

returns:  true if the simulation is done, otherwise false
***************************************************************/
bool done()
{
    return entryQueue.empty() &&
           readyQueue.empty() &&
           inputQueue.empty() &&
           outputQueue.empty() &&
           active == NULL &&
           iActive == NULL &&
           oActive == NULL;
}

/***************************************************************
function: countInUse

use:      counts how many process slots are currently being
          used in the system. this includes active devices
          and the ready and waiting queues.

arguments: none

returns:  total number of processes currently in use
***************************************************************/
int countInUse()
{
    int count = 0;

    if (active != NULL) count++;
    if (iActive != NULL) count++;
    if (oActive != NULL) count++;

    count += readyQueue.size();
    count += inputQueue.size();
    count += outputQueue.size();

    return count;
}

/***************************************************************
function: loadArrivedProcesses

use:      moves newly arrived processes from the entry queue
          to the ready queue when there is room in the
          system.

arguments: none

returns:  nothing
***************************************************************/
void loadArrivedProcesses()
{
    while (!entryQueue.empty() &&
           countInUse() < IN_USE &&
           ((timerValue == 0 && entryQueue.front()->arrivalTime == 0) ||
            (timerValue > entryQueue.front()->arrivalTime)))
    {
        Process *p = entryQueue.front();
        entryQueue.pop_front();

        if (p->startTime == -1)
        {
            p->startTime = timerValue;
        }

        readyQueue.push_back(p);

        cout << "\nProcess " << p->pid
             << " moved from the Entry Queue into the Ready Queue at time "
             << timerValue << "\n\n";
    }
}

/***************************************************************
function: loadActive

use:      loads the cpu with the next process from the ready
          queue if the cpu is free.

arguments: none

returns:  nothing
***************************************************************/
void loadActive()
{
    if (active == NULL)
    {
        if (!readyQueue.empty())
        {
            active = readyQueue.front();
            readyQueue.pop_front();
        }
        else
        {
            loadArrivedProcesses();

            if (!readyQueue.empty())
            {
                active = readyQueue.front();
                readyQueue.pop_front();
            }
        }
    }
}

/***************************************************************
function: loadInputActive

use:      loads the input device with the next process from
          the input queue if the device is free.

arguments: none

returns:  nothing
***************************************************************/
void loadInputActive()
{
    if (iActive == NULL && !inputQueue.empty())
    {
        iActive = inputQueue.front();
        inputQueue.pop_front();
    }
}

/***************************************************************
function: loadOutputActive

use:      loads the output device with the next process from
          the output queue if the device is free.

arguments: none

returns:  nothing
***************************************************************/
void loadOutputActive()
{
    if (oActive == NULL && !outputQueue.empty())
    {
        oActive = outputQueue.front();
        outputQueue.pop_front();
    }
}

/***************************************************************
function: processActive

use:      runs one unit of cpu time for the active process.
          it handles cpu burst completion and round robin
          quantum expiration.

arguments: none

returns:  nothing
***************************************************************/
void processActive()
{
    if (active == NULL)
    {
        return;
    }

    active->cpuTimer++;
    active->cpuTotal++;

    if (useRoundRobin)
    {
        quantumTimer++;
    }

    Burst current = active->history[active->sub];

    
    if (active->cpuTimer == current.length)
    {
        active->cpuTimer = 0;
        quantumTimer = 0;
        active->cpuCount++;
        active->sub++;

        Burst next = active->history[active->sub];

        if (next.type == 'I')
        {
            inputQueue.push_back(active);
            active = NULL;
        }
        else if (next.type == 'O')
        {
            outputQueue.push_back(active);
            active = NULL;
        }
        else if (next.type == 'N')
        {
            terminateProcess(active);
            active = NULL;
        }

        return;
    }

    
    if (useRoundRobin && quantumTimer == quantumValue)
    {
        quantumTimer = 0;
        readyQueue.push_back(active);
        active = NULL;
    }
}

/***************************************************************
function: processInputActive

use:      runs one unit of input time for the active input
          process. when the burst finishes, the process moves
          back to the ready queue.

arguments: none

returns:  nothing
***************************************************************/
void processInputActive()
{
    if (iActive == NULL)
    {
        return;
    }

    iActive->inputTimer++;
    iActive->inputTotal++;

    Burst current = iActive->history[iActive->sub];

    if (iActive->inputTimer == current.length)
    {
        iActive->inputTimer = 0;
        iActive->inputCount++;
        iActive->sub++;

        readyQueue.push_back(iActive);
        iActive = NULL;
    }
}

/***************************************************************
function: processOutputActive

use:      runs one unit of output time for the active output
          process. when the burst finishes, the process moves
          back to the ready queue.

arguments: none

returns:  nothing
***************************************************************/
void processOutputActive()
{
    if (oActive == NULL)
    {
        return;
    }

    oActive->outputTimer++;
    oActive->outputTotal++;

    Burst current = oActive->history[oActive->sub];

    if (oActive->outputTimer == current.length)
    {
        oActive->outputTimer = 0;
        oActive->outputCount++;
        oActive->sub++;

        readyQueue.push_back(oActive);
        oActive = NULL;
    }
}

/***************************************************************
function: updateWaitingTimes

use:      adds one unit of waiting time to every process in
          the ready, input, and output queues.

arguments: none

returns:  nothing
***************************************************************/
void updateWaitingTimes()
{
    for (Process *p : readyQueue)
    {
        p->waitTime++;
    }

    for (Process *p : inputQueue)
    {
        p->waitTime++;
    }

    for (Process *p : outputQueue)
    {
        p->waitTime++;
    }
}

/***************************************************************
function: terminateProcess

use:      finishes a process, records its ending time, stores
          it in the terminated list, and prints its summary.

arguments: 1. p - pointer to the process being terminated

returns:  nothing
***************************************************************/
void terminateProcess(Process *p)
{
    p->endTime = timerValue + 1;
    terminatedProcesses.push_back(p);

    cout << "\nProcess " << p->pid << " has ended.\n";
    cout << "Name:  " << p->name << "\n";
    cout << "Started at time " << p->startTime
         << " and ended at time " << p->endTime << "\n";
    cout << "Total CPU time = " << p->cpuTotal
         << " in " << p->cpuCount << " CPU bursts\n";
    cout << "Total Input time =  " << p->inputTotal
         << " in " << p->inputCount << " Input burst";
    if (p->inputCount != 1) cout << "s";
    cout << "\n";
    cout << "Total Output time =  " << p->outputTotal
         << " in " << p->outputCount << " Output burst";
    if (p->outputCount != 1) cout << "s";
    cout << "\n";
    cout << "Time spent in waiting:  " << p->waitTime << "\n\n";
}

/***************************************************************
function: printQueue

use:      prints the process ids stored in a queue. if the
          queue is empty, it prints the empty message.

arguments: 1. q - queue of process pointers to print

returns:  nothing
***************************************************************/
void printQueue(const deque<Process*>& q)
{
    if (q.empty())
    {
        cout << "(Empty)\n";
        return;
    }

    for (Process *p : q)
    {
        cout << p->pid << "    ";
    }

    cout << "\n";
}

/***************************************************************
function: printStatus

use:      prints the current state of the simulation,
          including the active processes and all queues.

arguments: none

returns:  nothing
***************************************************************/
void printStatus()
{
    cout << "\nStatus at time " << timerValue << "\n";
    cout << "Active is " << (active ? active->pid : 0) << "\n";
    cout << "IActive is " << (iActive ? iActive->pid : 0) << "\n";
    cout << "OActive is " << (oActive ? oActive->pid : 0) << "\n";

    cout << "Contents of the Entry Queue\n";
    printQueue(entryQueue);

    cout << "Contents of the Ready Queue:\n";
    printQueue(readyQueue);

    cout << "Contents of the Input Queue:\n";
    printQueue(inputQueue);

    cout << "Contents of the Output Queue:\n";
    printQueue(outputQueue);

    cout << "\n";
}

/***************************************************************
function: printFinalSummary

use:      prints the final results of the simulation,
          including idle time, completed processes, average
          waiting time, and queue contents.

arguments: none

returns:  nothing
***************************************************************/
void printFinalSummary()
{
    int totalWait = 0;
    for (Process *p : terminatedProcesses)
    {
        totalWait += p->waitTime;
    }

    int avgWait = 0;
    if (!terminatedProcesses.empty())
    {
        avgWait = totalWait / (int)terminatedProcesses.size();
    }

    cout << "\nThe run has ended.\n";
    cout << "The final value of the timer was:  " << timerValue << "\n";
    cout << "The amount of time spent idle was:  " << idleTime << "\n";
    cout << "Number of terminated processes = " << terminatedProcesses.size() << "\n";
    cout << "Average waiting time for all terminated processes = " << avgWait << "\n";
    cout << "Active is " << (active ? active->pid : 0) << "\n";
    cout << "IActive is " << (iActive ? iActive->pid : 0) << "\n";
    cout << "OActive is " << (oActive ? oActive->pid : 0) << "\n";

    cout << "Contents of the Entry Queue:\n";
    printQueue(entryQueue);

    cout << "Contents of the Ready Queue:\n";
    printQueue(readyQueue);

    cout << "Contents of the Input Queue:\n";
    printQueue(inputQueue);

    cout << "Contents of the Output Queue:\n";
    printQueue(outputQueue);
}

/***************************************************************
function: cleanup

use:      deletes all dynamically allocated process objects.

arguments: none

returns:  nothing
***************************************************************/
void cleanup()
{
    for (Process *p : allProcesses)
    {
        delete p;
    }
}