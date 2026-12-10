/********************************************************************
CSCI 480 - Programming Assignment 2 - Spring 2026
Programmer: Syed Mohammed Ibaad Ul Haq
Section: 1
Date Due: 2/17/26

Purpose:
This program simulates an intergalactic space race using multiple
processes and UNIX pipes. A parent process acts as the control center,
while multiple child processes represent spaceships that report their
progress back to the parent using inter-process communication.
*********************************************************************/

#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <signal.h>

using namespace std;

//constants
const int NUM_SHIPS = 5;
const int GOAL_DISTANCE = 1000;
const int FUEL_CAPACITY = 300;
const int MIN_PROGRESS = 10;
const int MAX_PROGRESS = 50;

const int READ_END = 0;
const int WRITE_END = 1;

struct ShipUpdate
{
    int ship_id;
    pid_t pid;
    int distance;
    int fuel;
    int finished; // 0 = still racing, 1 = finished
};

//function prototypes
void control_center();
void spaceship(int ship_id, int write_fd);
int randBetween(int low, int high);

int randBetween(int low, int high)
{
    return low + (rand() % (high - low + 1));
}

string makeBar(int distance)
{
    int bars = distance / 50;   // 1 "=" per 50 light-years
    return string(bars, '=');
}

/***************************************************************
Function: main

use:      Entry point of the program. Initializes the simulation
          by calling the control center logic.

arguments: none

rreturns:  0 on success
***************************************************************/
int main()
{
    cout << "Intergalactic Space Race Simulation\n";
    cout << "----------------------------------\n";

    control_center();

    return 0;
}
/***************************************************************
Function: printLeaderboard

use:      clears the screen and prints the current status of all
          spaceships in a tabular leaderboard format

arguments: 1. dist[] array of distances for each ship
           2. fuel[] array of fuel levels for each ship
           3. pid[] array of process IDs for each ship
           4. winnerShip the index of the winner (-1 if no winner)

returns:  nothing
***************************************************************/
void printLeaderboard(const int dist[], const int fuel[], const pid_t pid[], int winnerShip)
{
    //clear screen and move cursor home
    cout << "\033[2J\033[1;1H";

    cout << "🚀 Intergalactic Space Race Leaderboard 🚀\n";
    cout << "-------------------------------------------------------\n\n";

    for (int i = 0; i < NUM_SHIPS; i++)
    {
        string bar = makeBar(dist[i]);

        
        cout << "Spaceship " << (i + 1) << " (🚀" << pid[i] << "): "
             << bar << " " << dist[i] << " light-years, Fuel: " << fuel[i] << "\n\n";
    }

    cout << "--------------------------------------------------------\n\n";

    if (winnerShip != -1)
    {
        cout << "🎉🚀 Spaceship " << (winnerShip + 1) << " wins the race! 🚀🎉\n";
    }
}

/***************************************************************
Function: control_center

use:      the parent process logic. creates pipes, forks child 
          processes, reads updates from pipes, and manages the 
          leaderboard display and process cleanup

arguments: none

returns:  nothing
***************************************************************/
void control_center()
{
    cout << "[Control Center] Initializing race...\n";

    //seed RNG in parent
    srand(time(nullptr));

    int pipes[NUM_SHIPS][2];
    pid_t pids[NUM_SHIPS];

    //create one pipe per spaceship
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        if (pipe(pipes[i]) == -1)
        {
            perror("pipe");
            exit(1);
        }
    }

    //fork NUM_SHIPS children
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork");
            exit(1);
        }

        if (pid == 0)
        {
            //child: seed RNG so ships differ
            srand(time(nullptr) ^ getpid());

            //child will write to its own pipe
            close(pipes[i][READ_END]);

            //close all unrelated pipes
            for (int j = 0; j < NUM_SHIPS; j++)
            {
                if (j != i)
                {
                    close(pipes[j][READ_END]);
                    close(pipes[j][WRITE_END]);
                }
            }

            spaceship(i, pipes[i][WRITE_END]);

            close(pipes[i][WRITE_END]);
            _exit(0);
        }
        else
        {
            //store pid and close write end
            pids[i] = pid;
            close(pipes[i][WRITE_END]);
        }
    }

    //repeatedly read updates until all ships finished
    int dist[NUM_SHIPS] = {0};
int fuel[NUM_SHIPS];
pid_t shipPid[NUM_SHIPS];

for (int i = 0; i < NUM_SHIPS; i++)
{
    fuel[i] = FUEL_CAPACITY;
    shipPid[i] = pids[i]; // temporary until first message arrives
}

int winnerShip = -1;

cout << "[Control Center] Race started!\n";

//keep running until a winner is found
while (winnerShip == -1)
{
    //read one update from each ship (one "iteration")
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        ShipUpdate msg;
        ssize_t bytes = read(pipes[i][READ_END], &msg, sizeof(msg));

        if (bytes == (ssize_t)sizeof(msg))
        {
            dist[i] = msg.distance;
            fuel[i] = msg.fuel;
            shipPid[i] = msg.pid;

            if (msg.distance >= GOAL_DISTANCE && winnerShip == -1)
            {
                winnerShip = i;
            }
        }
        else
        {
            
        }
    }

    //print the refreshed leaderboard
    printLeaderboard(dist, fuel, shipPid, winnerShip);

    //parent sleeps between iterations 
    sleep(1);
}

//winner found 
for (int i = 0; i < NUM_SHIPS; i++)
{
    if (i != winnerShip)
    {
        kill(pids[i], SIGTERM);
    }
}
//after the winner is found and SIGTERM is sent
for (int i = 0; i < NUM_SHIPS; i++) {
    wait(NULL); 
}
//close the read ends of the pipes before exiting
for (int i = 0; i < NUM_SHIPS; i++) {
    close(pipes[i][READ_END]);
}
}

/***************************************************************
Function: spaceship

use:      the child process logic. simulates a ship moving and
          refueling. Sends periodic updates to the parent

arguments: 1. ship_id integer identifier for the ship
           2. write_fd file descriptor for the pipe write end

returns:  nothing
***************************************************************/
void spaceship(int ship_id, int write_fd)
{
    ShipUpdate msg;
    msg.ship_id = ship_id;
    msg.pid = getpid();
    msg.distance = 0;
    msg.fuel = FUEL_CAPACITY;
    msg.finished = 0;

    while (msg.finished == 0)
    {
        sleep(1);

        int progress = randBetween(MIN_PROGRESS, MAX_PROGRESS);

        if (msg.fuel < progress)
        {
            progress = 0;
            msg.fuel = FUEL_CAPACITY;
        }
        else
        {
            msg.distance += progress;
            msg.fuel -= progress;
        }

        //finish condition
        if (msg.distance >= GOAL_DISTANCE)
        {
            msg.distance = GOAL_DISTANCE;
            msg.finished = 1;
        }

        //send update to parent
        ssize_t bytes = write(write_fd, &msg, sizeof(msg));
        if (bytes != (ssize_t)sizeof(msg))
        {
            perror("write");
            break;
        }
    }
}