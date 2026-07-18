#include<bits/stdc++.h>
#include <cstring>
using namespace std;

void worstFit(int blockSize[], int m, int processSize[],int n)
{
    int allocation[n];

    memset(allocation, -1, sizeof(allocation));

    for (int i=0; i<n; i++)
    {
        int wstIdx = -1;
        for (int j=0; j<m; j++)
        {
            if (blockSize[j] >= processSize[i])
            {
                if (wstIdx == -1)
                    wstIdx = j;
                else if (blockSize[wstIdx] < blockSize[j])
                    wstIdx = j;
            }
        }

        if (wstIdx != -1)
        {
            allocation[i] = wstIdx;

            blockSize[wstIdx] -= processSize[i];
        }
    }

    cout << "\nProcess No.\tProcess Size\tBlock no.\n";
    for (int i = 0; i < n; i++)
    {
        cout << " " << i+1 << "\t\t" << processSize[i] << "\t\t";
        if (allocation[i] != -1)
            cout << allocation[i] + 1;
        else
            cout << "Not Allocated";
        cout << endl;
    }
}

int main(int argc, char* argv[])
{
    int blockSize[100], processSize[100], m, n;
    
    if(argc < 3) {
        // Default values
        int defaultBlockSize[] = {100, 500, 200, 300, 600};
        int defaultProcessSize[] = {212, 417, 112, 426};
        m = sizeof(defaultBlockSize)/sizeof(defaultBlockSize[0]);
        n = sizeof(defaultProcessSize)/sizeof(defaultProcessSize[0]);
        for(int i = 0; i < m; i++) blockSize[i] = defaultBlockSize[i];
        for(int i = 0; i < n; i++) processSize[i] = defaultProcessSize[i];
    } else {
        m = atoi(argv[1]);
        n = atoi(argv[2]);
        
        int argIndex = 3;
        for(int i = 0; i < m; i++)
            blockSize[i] = atoi(argv[argIndex++]);
        
        for(int i = 0; i < n; i++)
            processSize[i] = atoi(argv[argIndex++]);
    }

    worstFit(blockSize, m, processSize, n);

    return 0 ;
}
