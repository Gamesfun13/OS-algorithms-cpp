#include <iostream>
using namespace std;

const int N=10;
const int M=10;
int Available[N];
int Max[N][M];
int Allocation[N][M];
int Need[N][M];
int Work[N];
int Finish[M];
int process[M];
int seq[N];

void safety_algo(int n,int m)
{
    int ind=0;
    bool T=true;
    
    for(int z=0; z<n; z++)
    {
        for (int j=0; j<n; j++)
        {
            if(Finish[j]==0)
            {
                T=true;
                for (int k=0; k<m; k++)
                {
                    if((Need[j][k]> Work[k])  )
                    {
                        T=false;
                        break;
                    }
                }
                if (T)
                {
                    seq[ind++]=j;
                    for (int y = 0; y < m; y++)
                        Work[y] += Allocation[j][y];
                    Finish[j]=1;
                }
            }
        }
    }
    int flag = 1;
    for(int i=0; i<n; i++)
    {
        if(Finish[i]==0)
        {
            flag=0;
            printf("The following system is not safe");
            break;
        }
    }
    if(flag==1)
    {
        printf("Following is the SAFE Sequence\n");
        for (int i = 0; i < n - 1; i++)
            printf(" P%d ->", seq[i]);
        printf(" P%d", seq[n - 1]);
    }
}

void Func(int n,int m)
{

    for (int i=0; i<n; i++)
    {
        Finish[i]=0;
    }
    cout<<"\n";
    for (int i=0; i<m; i++)
    {
        int R_Avail;
        cout<<"Enter Resource "<< i <<" Available :";
        cin>>R_Avail;
        Work[i]=Available[i]=R_Avail;
    }
    for (int i=0; i<n; i++)
    {
        int R_MaxResource;
        cout<<"\n";
        for (int j=0; j<m; j++)
        {
            cout<<"Enter Max Resource "<< j <<" For Process "<<i<< " : ";
            cin>>R_MaxResource;
            Max[i][j]=R_MaxResource;
        }
    }

    for (int i=0; i<n; i++)
    {
        int R_AllocResource;
        cout<<"\n";
        for (int j=0; j<m; j++)
        {
            cout<<"Enter Allocated Resource "<< j <<" For Process "<<i<<" : ";
            cin>>R_AllocResource;
            Work[j]-=R_AllocResource;
            Allocation[i][j]=R_AllocResource;
        }
    }
    for (int i=0; i<n; i++)
    {
        for (int j=0; j<m; j++)
        {
            Need[i][j]=Max[i][j]-Allocation[i][j];
        }
    }

    safety_algo(n,m);
}

int main(int argc, char* argv[])
{
    if(argc < 3) {
        cout<<"Usage: "<<argv[0]<<" <total_processes> <total_resources> <available_r0> <available_r1> ... <max_p0_r0> <max_p0_r1> ... <alloc_p0_r0> <alloc_p0_r1> ..."<<endl;
        return 1;
    }
    
    int n = atoi(argv[1]);
    int m = atoi(argv[2]);
    
    if(argc < 4) {
        int total_resource, total_process;
        cout<<"\nEnter Total Resources: ";
        cin>>total_resource;
        cout<<"\nEnter Total process: ";
        cin>>total_process;
        Func(total_process, total_resource);
    } else {
        int argIndex = 3;
        
        for (int i=0; i<n; i++)
            Finish[i] = 0;

        // Read Available resources (these are the currently FREE resources)
        for (int i=0; i<m; i++)
        {
            Work[i] = Available[i] = atoi(argv[argIndex++]);
        }
        
        for (int i=0; i<n; i++)
        {
            for (int j=0; j<m; j++)
            {
                Max[i][j] = atoi(argv[argIndex++]);
            }
        }
        
        for (int i=0; i<n; i++)
        {
            for (int j=0; j<m; j++)
            {
                int alloc = atoi(argv[argIndex++]);
                Allocation[i][j] = alloc;
            }
        }
        
        for (int i=0; i<n; i++)
        {
            for (int j=0; j<m; j++)
            {
                Need[i][j] = Max[i][j] - Allocation[i][j];
            }
        }
        
        safety_algo(n, m);
    }

    return 0;
}
