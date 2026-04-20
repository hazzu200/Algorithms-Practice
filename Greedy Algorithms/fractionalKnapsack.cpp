#include <iostream>
#include <vector>

using namespace std;




struct Item{
    int value; 
    int weight; 
    double ratio;

    Item(int v, int w ){
        value = v;
        weight = w;
        ratio = (double) v/w;
    }
};
bool compare(Item a, Item b){
    return a.ratio > b.ratio;
}

double fractionalKnapsack(vector<Item> items, int n , int maxWeight, vector<int> weights, vector<int> values){
    
    sort(items.begin(), items.end(), compare);

    double totalValue = 0.0;
    double currentWeight = 0.0;

    for (int i = 0; i < n; i++)
    {
        /* code */
        if (currentWeight + items[i].weight <= maxWeight)
        {
            /* code */
            totalValue += items[i].value;
            currentWeight += items[i].weight;
        }else{
            int remainingWeight = maxWeight - currentWeight;
            totalValue += items[i].ratio * remainingWeight;
        }
        
    }

    return totalValue;
    

}


int main(){

    vector<int> weights  = {10,20,30};
    vector<int> values = {60,100,120};
    vector<Item> items;


    int maxWeight = 50; 

    int n = values.size();

    for (int i = 0; i < n; i++)
    {
        /* code */
       items.push_back(Item(values[i], weights[i]));

    }

    cout << fractionalKnapsack(items, n ,maxWeight, weights, values ) << endl;
    
  
}