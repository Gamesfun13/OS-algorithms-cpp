#include <iostream>
#include <bits/stdc++.h>
using namespace std;

const int N=100;

int n;
struct process
{
    int id;
    int burst_time;
    int arrival_time;
    int waiting_time;
    int finishing_time;
    int turn_around_time;
};
process P[N];

void SJF()
{
    int complete,current_time,index,minimum;
    double total_waiting_time = 0.0;
    double total_turn_around_time = 0.0;

    index = -1;
    complete = 0;
    current_time = 0;
    minimum = INT_MAX;

    while(complete < n)
    {
        for(int i=0; i<n; i++)
        {
            if(P[i].arrival_time <= current_time)
            {
                if(P[i].burst_time < minimum && P[i].finishing_time == 0)
                {
                    index = i;
                    minimum = P[i].burst_time;
                }
            }
        }

        if(index >= 0)
        {
            complete++;
            minimum = INT_MAX;
            current_time += P[index].burst_time;
            P[index].finishing_time = current_time;
            P[index].turn_around_time = P[index].finishing_time - P[index].arrival_time;
            P[index].waiting_time =  P[index].turn_around_time- P[index].burst_time;

            total_waiting_time += P[index].waiting_time;
            total_turn_around_time += P[index].turn_around_time;

            index = -1;
        }
        else
        {
            current_time++;
        }
    }

    cout<<"Average Waiting Time: "<<(total_waiting_time/n)<<"\n";
    cout<<"Average Turn Around Time: "<<(total_turn_around_time/n)<<"\n";
}

int main(int argc, char* argv[])
{
    // Interactive: ./sjf
    // CLI:        ./sjf <n> <arrival0> <burst0> ... (2 values per process)
    if(argc == 1) {
        cout<<"Enter number of processes: ";
        cin>>n;
        for (int i=0; i<n; i++)
        {
            P[i].id=i;
            P[i].finishing_time = 0;
            cout<<"Enter the process "<<i<< " Arrival Time :";
            cin>>P[i].arrival_time;
            cout<<"Enter the process "<<i<< " Burst Time :";
            cin>>P[i].burst_time;
        }
    } else if(argc >= 2) {
        n = atoi(argv[1]);
        int needed = 2 + 2 * n; // prog + n + (arrival,burst)*n
        if(argc < needed) {
            cout<<"Usage: "<<argv[0]<<" <n> <arrival0> <burst0> <arrival1> <burst1> ..."<<endl;
            cout<<"Expected "<<(needed - 1)<<" arguments after program name for "<<n
                <<" processes, got "<<(argc - 1)<<"."<<endl;
            cout<<"Example: "<<argv[0]<<" 3 0 24 0 3 0 3"<<endl;
            return 1;
        }
        int argIndex = 2;
        for (int i=0; i<n; i++)
        {
            P[i].id=i;
            P[i].finishing_time = 0;
            P[i].arrival_time = atoi(argv[argIndex++]);
            P[i].burst_time = atoi(argv[argIndex++]);
        }
    }

    SJF();
    cout << "\nProcesses"<< "\tBurst time  "<< "\tWaiting time" << "\tTurn around time\n";
    for (int i=0;i<n;i++)
    {
        cout<<P[i].id<<"\t\t"<<P[i].burst_time;
        cout<<"\t\t" <<P[i].waiting_time<<"\t\t"<<P[i].turn_around_time<<endl;
    }

    return 0;
}
