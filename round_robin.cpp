#include <bits/stdc++.h>
using namespace std;

const int N=100005;

int n,quantum_time;
struct process
{
    int id;
    int burst_time;
    int arrival_time;
    int waiting_time;
    int finishing_time;
    int turn_around_time;
    int remaining_time;
};
process P[N];

void RoundRobin()
{
    int complete,current_time,change;
    double total_waiting_time = 0.0;
    double total_turn_around_time = 0.0;

    for(int i=0; i<n; i++)
        P[i].remaining_time = P[i].burst_time;

    complete = 0;
    current_time = 0;

    while(complete < n)
    {
        change = 0;
        for(int i=0; i<n; i++)
        {
            if(P[i].arrival_time <= current_time && P[i].remaining_time > 0)
            {
                if(P[i].remaining_time <= quantum_time)
                {
                    complete++;
                    current_time += P[i].remaining_time;

                    P[i].finishing_time = current_time;
                    P[i].turn_around_time = P[i].finishing_time - P[i].arrival_time;
                    P[i].waiting_time = P[i].turn_around_time - P[i].burst_time;

                    total_waiting_time += P[i].waiting_time;
                    total_turn_around_time += P[i].turn_around_time;

                    P[i].remaining_time = 0;
                }
                else
                {
                    current_time += quantum_time;
                    P[i].remaining_time -= quantum_time;
                }
                change++;
            }
        }
        if(change == 0)
        {
            current_time++;
        }
    }
    cout<<fixed<<setprecision(2);
    cout<<"Average Waiting Time: "<<(total_waiting_time/n)<<"\n";
    cout<<"Average Turn Around Time: "<<(total_turn_around_time/n)<<"\n";
    return;
}

int main(int argc, char* argv[])
{
    // Interactive: ./round_robin
    // CLI:        ./round_robin <n> <quantum> <arrival0> <burst0> ...
    if(argc == 1) {
        cout<<"Enter number of processes: ";
        cin>>n;
        cout<<"Enter quantum time: ";
        cin>>quantum_time;
        for (int i=0; i<n; i++)
        {
            P[i].id=i;
            cout<<"Enter the process "<<i<< " Arrival Time :";
            cin>>P[i].arrival_time;
            cout<<"Enter the process "<<i<< " Burst Time :";
            cin>>P[i].burst_time;
        }
    } else {
        if(argc < 3) {
            cout<<"Usage: "<<argv[0]<<" <n> <quantum> <arrival0> <burst0> ..."<<endl;
            return 1;
        }
        n = atoi(argv[1]);
        quantum_time = atoi(argv[2]);
        int needed = 3 + 2 * n; // prog + n + quantum + (arrival,burst)*n
        if(argc < needed) {
            cout<<"Usage: "<<argv[0]<<" <n> <quantum> <arrival0> <burst0> ..."<<endl;
            cout<<"Expected "<<(needed - 1)<<" arguments after program name for "<<n
                <<" processes, got "<<(argc - 1)<<"."<<endl;
            cout<<"Example: "<<argv[0]<<" 3 2 0 24 0 3 0 3"<<endl;
            return 1;
        }
        int argIndex = 3;
        for (int i=0; i<n; i++)
        {
            P[i].id=i;
            P[i].arrival_time = atoi(argv[argIndex++]);
            P[i].burst_time = atoi(argv[argIndex++]);
        }
    }

    RoundRobin();

    cout << "\nProcesses"<< "\tBurst time  "<< "\tWaiting time" << "\tTurn around time\n";
    for (int i=0;i<n;i++)
    {
        cout<<P[i].id<<"\t\t"<<P[i].burst_time;
        cout<<"\t\t" <<P[i].waiting_time<<"\t\t"<<P[i].turn_around_time<<endl;
    }



    return 0;
}
