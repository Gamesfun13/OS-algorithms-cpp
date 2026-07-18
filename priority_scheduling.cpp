#include <bits/stdc++.h>
using namespace std;

const int N=100005;

struct process
{
    int priority;
    int id;
    int burst_time;
    int arrival_time;
    int waiting_time;
    int finishing_time;
    int turn_around_time;
};

int n;
process P[N];

bool operator<(process A, process B)
{
    if(A.priority < B.priority)
    {
        return true;
    }
    if(A.priority == B.priority)
    {
        return A.arrival_time < B.arrival_time;
    }
    return false;
}


void Priority(void)
{
    sort(P, P+n);
    double total_waiting_time = 0.0;
    double total_turn_around_time = 0.0;

    P[0].finishing_time = P[0].burst_time;
    P[0].turn_around_time = P[0].finishing_time - P[0].arrival_time;
    P[0].waiting_time = P[0].turn_around_time - P[0].burst_time;
    total_waiting_time += P[0].waiting_time;
    total_turn_around_time += P[0].turn_around_time;

    for(int i=1; i<n; i++)
    {
        P[i].finishing_time = P[i-1].finishing_time + P[i].burst_time;
        P[i].turn_around_time = P[i].finishing_time - P[i].arrival_time;
        P[i].waiting_time = P[i].turn_around_time - P[i].burst_time;

        total_waiting_time += P[i].waiting_time;
        total_turn_around_time += P[i].turn_around_time;
    }
    cout<<fixed<<setprecision(2);
    cout<<"Average Waiting Time: "<<(total_waiting_time/n)<<"\n";
    cout<<"Average Turn Around Time: "<<(total_turn_around_time/n)<<"\n";
    return;
}

int main(int argc, char* argv[])
{
    // Interactive: ./priority
    // CLI:        ./priority <n> <arrival0> <burst0> <priority0> ...
    if(argc == 1) {
        cout<<"Enter number of processes: ";
        cin>>n;
        for (int i=0; i<n; i++)
        {
            P[i].id=i;
            cout<<"Enter the process "<<i<< " Arrival Time :";
            cin>>P[i].arrival_time;
            cout<<"Enter the process "<<i<< " Burst Time :";
            cin>>P[i].burst_time;
            cout<<"Process Priorities: ";
            cin>>P[i].priority;
        }
    } else {
        n = atoi(argv[1]);
        int needed = 2 + 3 * n; // prog + n + (arrival,burst,priority)*n
        if(argc < needed) {
            cout<<"Usage: "<<argv[0]<<" <n> <arrival0> <burst0> <priority0> ..."<<endl;
            cout<<"Expected "<<(needed - 1)<<" arguments after program name for "<<n
                <<" processes, got "<<(argc - 1)<<"."<<endl;
            cout<<"Example: "<<argv[0]<<" 3 0 24 2 0 3 1 0 3 3"<<endl;
            return 1;
        }
        int argIndex = 2;
        for (int i=0; i<n; i++)
        {
            P[i].id=i;
            P[i].arrival_time = atoi(argv[argIndex++]);
            P[i].burst_time = atoi(argv[argIndex++]);
            P[i].priority = atoi(argv[argIndex++]);
        }
    }

    Priority();

    cout << "\nProcesses"<< "\tBurst time  "<< "\tWaiting time" << "\tTurn around time\n";
    for (int i=0;i<n;i++)
    {
        cout<<P[i].id<<"\t\t"<<P[i].burst_time;
        cout<<"\t\t" <<P[i].waiting_time<<"\t\t"<<P[i].turn_around_time<<endl;
    }


    return 0;
}
