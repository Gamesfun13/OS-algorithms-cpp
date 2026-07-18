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


bool CompareAT(struct ready_Q p1,struct ready_Q p2)
{
    return (p1.arrival_time<p2.arrival_time);

}

int main()
{

    int n;
    cout<<"Enter the number of process: ";
    cin>>n;
    cout<<endl;

    Func(n);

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
    }

    sort(process,process+n,CompareAT);
    cout<<"Program Start pattern:"<<endl;
    for (int i=0;i<n;i++)
    {
        cout<<"\np[" <<process[i].name<<"]";
    }


    for (int i=0; i<n; i++)
    {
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

