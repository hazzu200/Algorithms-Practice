#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

struct Job
{
    int profit;
    int deadline;

    Job(int p, int d)
    {
        profit = p;
        deadline = d;
    }
};
bool compare(Job a, Job b)
{
    return a.profit > b.profit;
}
void jobSelecting(int n, vector<int> &profit, vector<int> &deadline, vector<Job> &jobs)
{
    sort(jobs.begin(), jobs.end(), compare);
    int jobCount;
    int totalProfit;
    int max_deadline = 0;
    for (int i = 0; i < n; i++)
    {
        if (jobs[i].deadline > max_deadline)
        {
            max_deadline = jobs[i].deadline;
        }
    }
    vector<int> slotUsed(max_deadline + 1, -1);
    for (int i = 0; i < n; i++)
    {
        /* code */
        Job currentJob = jobs[i];
        for (int j = currentJob.deadline; j >= 1; j++)
        {
            /* code */
            if (slotUsed[j] == -1)
            {
                slotUsed[j] = 1;
                totalProfit+= currentJob.profit;
                jobCount++ ;
                break;
                /* code */
            }
            
        }
        
        
    }
}

int main()
{

    vector<int> profit = {100, 19, 27, 25, 15};
    vector<int> deadline = {2, 1, 2, 1, 3};
    int n = profit.size(); // Number of jobs
    vector<Job> jobs;

    for (int i = 0; i < n; i++)
    {
        /* code */
        jobs.push_back(Job(profit[i], deadline[i]));
    }

    return 0;
}