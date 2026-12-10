/********************************************************************
CSCI 480 - Programming Assignment #1 - Spring 2026
Programmer: Syed Mohammed Ibaad Ul Haq
Section: 1
Date Due: 1/28/2026

Purpose:
This program reads information from the Linux /proc virtual file system
to report details about the operating system, processors, system uptime,
CPU usage statistics, and swap space. The program parses several /proc
files and formats the results into clear, human-readable output.
*********************************************************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <set>
#include <unistd.h>   

using namespace std;

static string readFirstLine(const string& path)
{
    ifstream in(path);
    if (!in)
    {
        return "[ERROR: could not open " + path + "]";
    }
    string line;
    getline(in, line);
    return line;
}

static void secondsToDHMS(double totalSeconds, long& days, long& hours, long& mins, double& secs)
{
    long whole = (long)totalSeconds;
    days = whole / 86400;
    whole %= 86400;
    hours = whole / 3600;
    whole %= 3600;
    mins = whole / 60;
    whole %= 60;
    secs = (double)whole + (totalSeconds - (long)totalSeconds); // keep fractional part
}

int main()
{
    string hostname = readFirstLine("/proc/sys/kernel/hostname");

    cout << "A: Questions about " << hostname << "'s OS:\n";
    cout << "1. The OS type is " << readFirstLine("/proc/sys/kernel/ostype") << ".\n";
    cout << "2. The hostname is " << hostname << ".\n";
    cout << "3. The OS release is " << readFirstLine("/proc/sys/kernel/osrelease") << ".\n";
    cout << "4. The OS version is " << readFirstLine("/proc/sys/kernel/version") << ".\n\n";

    cout << "B: Questions about " << hostname << "'s processors:\n";

    // -------- B5 + B6: parse /proc/cpuinfo --------
    ifstream cpuin("/proc/cpuinfo");
    int processorCount = 0;
    set<int> physicalIds;

    if (cpuin)
    {
        string line;
        while (getline(cpuin, line))
        {
            // Count logical processors
            if (line.rfind("processor", 0) == 0)
            {
                processorCount++;
            }

            // Collect unique physical IDs
            if (line.rfind("physical id", 0) == 0)
            {
                size_t pos = line.find(':');
                if (pos != string::npos)
                {
                    int id = stoi(line.substr(pos + 1));
                    physicalIds.insert(id);
                }
            }
        }
    }

    int physicalChipCount = (int)physicalIds.size();
    if (physicalChipCount == 0 && processorCount > 0)
    {
        physicalChipCount = 1;
    }

    // -------- B7: parse /proc/uptime --------
    ifstream upin("/proc/uptime");
    double uptimeSeconds = 0.0;
    if (upin)
    {
        upin >> uptimeSeconds;
    }

    long upDays = 0, upHours = 0, upMins = 0;
    double upSecs = 0.0;
    secondsToDHMS(uptimeSeconds, upDays, upHours, upMins, upSecs);

    cout << "5. There are " << processorCount << " processors.\n";
    cout << "6. There are " << physicalChipCount << " physical multi-core processors.\n";
    cout << "7. The system has been up for " << uptimeSeconds << " seconds, or "
         << upDays << " days, " << upHours << " hours, " << upMins << " minutes, and "
         << (long)upSecs << " seconds.\n\n";

    cout << "C: Questions about processor 0:\n";

// -------- C8 + C9 + C10: parse /proc/cpuinfo for processor 0 --------
ifstream cpuin2("/proc/cpuinfo");

string vendor0 = "";
string model0 = "";
int physAddrBits = -1;
int virtAddrBits = -1;

int currentProc = -1;

if (cpuin2)
{
    string line;
    while (getline(cpuin2, line))
    {
        //track which processor block we're in
        if (line.rfind("processor", 0) == 0)
        {
            size_t pos = line.find(':');
            if (pos != string::npos)
            {
                currentProc = stoi(line.substr(pos + 1));
            }
        }

        // only extract fields when we are in processor 0's section
        if (currentProc == 0)
        {
            if (line.rfind("vendor_id", 0) == 0)
            {
                size_t pos = line.find(':');
                if (pos != string::npos)
                {
                    vendor0 = line.substr(pos + 1);
                    // trim leading spaces/tabs
                    vendor0.erase(0, vendor0.find_first_not_of(" \t"));
                }
            }
            else if (line.rfind("model name", 0) == 0)
            {
                size_t pos = line.find(':');
                if (pos != string::npos)
                {
                    model0 = line.substr(pos + 1);
                    model0.erase(0, model0.find_first_not_of(" \t"));
                }
            }
            else if (line.rfind("address sizes", 0) == 0)
            {

                // extract the first two integers we see.
                string after = line;
                size_t pos = after.find(':');
                if (pos != string::npos)
                {
                    after = after.substr(pos + 1);
                }

                istringstream iss(after);
                int a = -1, b = -1;
                iss >> a; // first number
                if (a != -1)
                {
                    physAddrBits = a;
                }

                //skip until we find the next integer
                string tok;
                while (iss >> tok)
                {
                    // try convert token to int
                    try
                    {
                        b = stoi(tok);
                        virtAddrBits = b;
                        break;
                    }
                    catch (...)
                    {
                        // not a number, keep scanning
                    }
                }
            }

         // stop partsing if all 3 found
            if (!vendor0.empty() && !model0.empty() && physAddrBits != -1 && virtAddrBits != -1)
            {
                break;
            }
        }
    }
}

// print answers
if (vendor0.empty()) vendor0 = "[UNKNOWN]";
if (model0.empty()) model0 = "[UNKNOWN]";

cout << "8. The vendor of processor 0 is " << vendor0 << ".\n";
cout << "9. The model name of processor 0 is " << model0 << ".\n";

if (physAddrBits != -1 && virtAddrBits != -1)
{
    cout << "10. The physical address size is " << physAddrBits
         << " bits and the virtual address size is " << virtAddrBits << " bits.\n\n";
}
else
{
    cout << "10. The physical and virtual address sizes could not be determined.\n\n";
}

    cout << "D: Questions about processor 5:\n";

// -------- D11–D14: parse /proc/stat for cpu5 --------
ifstream statin("/proc/stat");

long long userJ = -1;
long long niceJ = -1;
long long systemJ = -1;
long long idleJ = -1;

if (statin)
{
    string line;
    while (getline(statin, line))
    {
        
        if (line.rfind("cpu5", 0) == 0)
        {
            istringstream iss(line);
            string label;
            iss >> label;               // cpu5
            iss >> userJ >> niceJ >> systemJ >> idleJ;  // first four numeric columns

            break;
        }
    }
}

//convert to seconds
long ticksPerSecond = sysconf(_SC_CLK_TCK);

double userSec = 0.0;
double systemSec = 0.0;
double idleSec = 0.0;

if (userJ != -1 && systemJ != -1 && idleJ != -1 && ticksPerSecond > 0)
{
    userSec = userJ / (double)ticksPerSecond;
    systemSec = systemJ / (double)ticksPerSecond;
    idleSec = idleJ / (double)ticksPerSecond;
}

long idleDays = 0, idleHours = 0, idleMins = 0;
double idleSecs = 0.0;
secondsToDHMS(idleSec, idleDays, idleHours, idleMins, idleSecs);

// print answers
if (userJ == -1)
{
    cout << "11. The user time for cpu5 could not be determined.\n";
    cout << "12. The system time for cpu5 could not be determined.\n";
    cout << "13. The idle time for cpu5 could not be determined.\n";
    cout << "14. The idle time for cpu5 could not be determined in days/hours/minutes/seconds.\n\n";
}
else
{
    cout << "11. The user time for cpu5 is " << userSec << " seconds.\n";
    cout << "12. The system time for cpu5 is " << systemSec << " seconds.\n";
    cout << "13. The idle time for cpu5 is " << idleSec << " seconds.\n";
    cout << "14. The idle time for cpu5 is " << idleDays << " days, "
         << idleHours << " hours, " << idleMins << " minutes, and "
         << (long)idleSecs << " seconds.\n\n";
}

    cout << "E: Question about the swap space:\n";
    // -------- E15: parse /proc/swaps --------
ifstream swapin("/proc/swaps");
long long swapKB = -1;

if (swapin)
{
    string header;
    getline(swapin, header); // first line is headers

    string line;
    if (getline(swapin, line))
    {
        
        istringstream iss(line);
        string filename, type;
        long long sizeKB, usedKB;
        int priority;

        if (iss >> filename >> type >> sizeKB >> usedKB >> priority)
        {
            swapKB = sizeKB;
        }
    }
}

if (swapKB == -1)
{
    cout << "15. The swap space size could not be determined.\n";
}
else
{
    long long swapMB = swapKB / 1024; // KB -> MB
    cout << "15. The swap space size is " << swapMB << " MB.\n";
}

    return 0;
}