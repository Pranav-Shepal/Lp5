#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
#include <algorithm>
#include <cstdlib>

using namespace std;
using namespace chrono;

// -------- Bubble Sequential --------
void bubbleSeq(vector<int>& a)
{
    int n = a.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
            }
        }
    }
}

// -------- Bubble Parallel --------
void bubblePar(vector<int>& a)
{
    int n = a.size();

    for (int i = 0; i < n; i++)
    {
        #pragma omp parallel for
        for (int j = (i % 2); j < n - 1; j += 2)
        {
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
            }
        }
    }
}

// -------- Merge --------
void merge(vector<int>& a, int low, int mid, int high)
{
    vector<int> temp;

    int left = low;
    int right = mid + 1;

    while (left <= mid && right <= high)
    {
        if (a[left] < a[right])
        {
            temp.push_back(a[left]);
            left++;
        }
        else
        {
            temp.push_back(a[right]);
            right++;
        }
    }

    while (left <= mid)
    {
        temp.push_back(a[left]);
        left++;
    }

    while (right <= high)
    {
        temp.push_back(a[right]);
        right++;
    }

    for (int i = low; i <= high; i++)
    {
        a[i] = temp[i - low];
    }
}

// -------- Merge Sequential --------
void mergeSeq(vector<int>& a, int low, int high)
{
    if (low >= high)
    {
        return;
    }

    int mid = (low + high) / 2;

    mergeSeq(a, low, mid);
    mergeSeq(a, mid + 1, high);

    merge(a, low, mid, high);
}

// -------- Merge Parallel --------
void mergePar(vector<int>& a, int low, int high)
{
    if (low >= high)
    {
        return;
    }

    int mid = (low + high) / 2;

    #pragma omp parallel sections
    {
        #pragma omp section
        {
            mergePar(a, low, mid);
        }

        #pragma omp section
        {
            mergePar(a, mid + 1, high);
        }
    }

    merge(a, low, mid, high);
}

int main()
{
    int n;
    cin >> n;

    vector<int> a(n), b;

    for (int i = 0; i < n; i++)
    {
        a[i] = rand() % 100;
    }

    // Bubble Sequential
    b = a;

    auto start = high_resolution_clock::now();

    bubbleSeq(b);

    auto end = high_resolution_clock::now();

    double t1 = duration<double>(end - start).count();

    // Bubble Parallel
    b = a;

    start = high_resolution_clock::now();

    bubblePar(b);

    end = high_resolution_clock::now();

    double t2 = duration<double>(end - start).count();

    cout << "\nBubble Seq: " << t1;
    cout << "\nBubble Par: " << t2;
    cout << "\nSpeedup: " << t1 / t2 << endl;

    // Merge Sequential
    b = a;

    start = high_resolution_clock::now();

    mergeSeq(b, 0, n - 1);

    end = high_resolution_clock::now();

    double t3 = duration<double>(end - start).count();

    // Merge Parallel
    b = a;

    start = high_resolution_clock::now();

    mergePar(b, 0, n - 1);

    end = high_resolution_clock::now();

    double t4 = duration<double>(end - start).count();

    cout << "\nMerge Seq: " << t3;
    cout << "\nMerge Par: " << t4;
    cout << "\nSpeedup: " << t3 / t4 << endl;

    return 0;
}