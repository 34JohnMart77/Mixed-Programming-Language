#include <iostream>
#include <string>
using namespace std;

int main(){
    string uniqueValue;
    int value;
     
    int limit = 10;

    cout << "Enter" << limit << "unique" << endl;
    for (int i = 0; i < 10; i++)
    {
        cout << "value" << endl;
        cin >> value;
    }
    if (find(uniqueValue.begin(), uniqueValue.end(), value) != uniqueValue.end())
    {
        cout << "value exist"<<endl;
    }
    else
    {
        uniqueValue. push_back(value) ;
        cout << "value does not exist" << "success" << endl;

    }
    cout << "The unique values are: " << endl;
    for (int i = 0; i < uniqueValue.size(); i++)
    {
        cout << uniqueValue[i] << " ";
    }

    cout << "" << endl;
    return 0;
}
