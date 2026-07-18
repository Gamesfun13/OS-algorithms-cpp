#include<iostream>
#include <algorithm>
#include<iomanip>

using namespace std;
void Func(int n);

struct ready_Q
{
    int name;
    int burst_time;
    int turnaround_time;
    int waiting_time;
    int arrival_time;
} process[10];



int main(int argc, char* argv[])
{
    if(argc < 2) {
        cout<<"Usage: "<<argv[0]<<" <number_of_processes> [arrival0] [burst0] [arrival1] [burst1] ..."<<endl;
        return 1;
    }
    
    int n = atoi(argv[1]);
    
    if(argc < 3) {
        cout<<"Enter the number of process: "<<n<<endl;
        Func(n);
    } else {
        // Parse input from arguments — uniform (arrival, burst) order for all processes
        int argIndex = 2;
        for (int i=0; i<n; i++)
        {
            process[i].name=i;
            process[i].arrival_time = atoi(argv[argIndex++]);
            process[i].burst_time = atoi(argv[argIndex++]);
            
            if(i==0)
            {
                process[i].waiting_time = 0;
                process[i].turnaround_time = process[i].burst_time;
            }
            else
            {
                process[i].waiting_time = process[i-1].waiting_time + process[i-1].burst_time;
                process[i].turnaround_time = process[i].waiting_time + process[i].burst_time;
            }
        }
    }

    // Print process table (same format as SJF, Priority, Round Robin)
    cout << "\nProcesses"<< "\tBurst time  "
         << "\tWaiting time" << "\tTurn around time\n";
    for (int i=0;i<n;i++)
    {
        cout<<process[i].name<<"\t\t"<<process[i].burst_time;
        cout<<"\t\t" <<process[i].waiting_time<<"\t\t"<<process[i].turnaround_time<<endl;
    }

    int totalWaiting_time=0;
    int totalTurnaround_time=0;
    for (int i=0;i<n;i++)
    {
        totalWaiting_time+=process[i].waiting_time;
        totalTurnaround_time+=process[i].turnaround_time;
    }
    cout<<"\nAvg Waiting Time: "<<(float)totalWaiting_time/n;
    cout<<"\nAvg Turn Around Time: "<<(float)totalTurnaround_time/n;

    return 0;
}

void Func(int n)
{

    for (int i=0; i<n; i++)
    {
        process[i].name=i;
        cout<<"Enter the process "<<i<< " Arrival Time :";
        cin>>process[i].arrival_time;
        cout<<"Enter the process "<<i<< " Burst Time :";
        cin>>process[i].burst_time;
        
        if(i==0)
        {
            process[i].waiting_time=0;
            process[i].turnaround_time = process[i].burst_time;
        }
        else
        {
            process[i].waiting_time=process[i-1].waiting_time+process[i-1].burst_time;
            process[i].turnaround_time=process[i].waiting_time+process[i].burst_time;
        }
    }

}