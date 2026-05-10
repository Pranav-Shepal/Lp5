#include<iostream>
#include<chrono>
#include<omp.h>

using namespace std;
using namespace chrono;

int main(){
    int n;
    cout<<"Enter the no of elements : ";
    cin>>n;

    int arr[n];
    cout<<"Enter the elements : ";
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }

    int sum=0;
    int min_val=arr[0];
    int max_val=arr[0];

    // sequential operation
    auto start=high_resolution_clock::now();
    int seq_sum=0, seq_min=arr[0], seq_max=arr[0];

    for(int i=0;i<n;i++){
        seq_sum+=arr[i];
        if(arr[i]<seq_min) seq_min=arr[i];
        if(arr[i]>seq_max) seq_max=arr[i];
    }

    double seq_avg=(double)seq_sum/n;

    auto end=high_resolution_clock::now();
    double time=duration<double>(end-start).count();

    cout<<"Seq sum : "<<seq_sum<<endl;
    cout<<"Seq min : "<<seq_min<<endl;
    cout<<"Seq max : "<<seq_max<<endl;
    cout<<"Seq avg : "<<seq_avg<<endl;
    cout<<"Seq time : "<<time<<endl;

    // parallel operation
    start=high_resolution_clock::now();
    #pragma omp parallel for reduction(+ : sum) reduction(min : min_val) reduction(max : max_val)

    for(int i=0;i<n;i++){
        sum+=arr[i];
        if(arr[i]<min_val) min_val=arr[i];
        if(arr[i]>max_val) max_val=arr[i];
    }

    double para_avg=(double)sum/n;
    end=high_resolution_clock::now();
    time=duration<double>(end-start).count();

    cout<<"\nSeq sum : "<<seq_sum<<endl;
    cout<<"para min : "<<seq_min<<endl;
    cout<<"para max : "<<seq_max<<endl;
    cout<<"para avg : "<<para_avg<<endl;
    cout<<"para avg : "<<para_avg<<endl;
    cout<<"para time : "<<time<<endl;
}