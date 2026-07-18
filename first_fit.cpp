#include<iostream>

using namespace std;

int main(int argc, char* argv[])
{
    int bsize[100], psize[100], bno, pno, flags[100], allocation[100], i, j;

    for(i = 0; i < 100; i++)
    {
        flags[i] = 0;
        allocation[i] = -1;
    }
    
    if(argc < 3) {
        cout<<"Enter no. of blocks: ";
        cin>>bno;
        cout<<"\nEnter size of each block: ";
        for(i = 0; i < bno; i++)
            cin>>bsize[i];

        cout<<"\nEnter no. of processes: ";
        cin>>pno;
        cout<<"\nEnter size of each process: ";
        for(i = 0; i < pno; i++)
            cin>>psize[i];
    } else {
        bno = atoi(argv[1]);
        pno = atoi(argv[2]);
        
        int argIndex = 3;
        for(i = 0; i < bno; i++)
            bsize[i] = atoi(argv[argIndex++]);
        
        for(i = 0; i < pno; i++)
            psize[i] = atoi(argv[argIndex++]);
    }
    for(i = 0; i < pno; i++)
        for(j = 0; j < bno; j++)
            if(flags[j] == 0 && bsize[j] >= psize[i])
            {
                allocation[j] = i;
                flags[j] = 1;
                break;
            }
    cout<<"\nBlock no.\tsize\t\tprocess no.\t\tsize";
    for(i = 0; i < bno; i++)
    {
        cout<<"\n"<< i+1<<"\t\t"<<bsize[i]<<"\t\t";
        if(flags[i] == 1)
            cout<<allocation[i]+1<<"\t\t\t"<<psize[allocation[i]];
        else
            cout<<"Not allocated";
    }
    return 0;
}
