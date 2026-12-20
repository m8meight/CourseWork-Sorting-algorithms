#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include <fstream>
#include <random>
#include <list>
using namespace std;
enum types { Sorted, Reverse, Random };
void merge(vector<int>& arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        }
        else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int left, int right)
{
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void bubbleSort(vector<int>& arr)
{
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i)
    {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j)
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        if (!swapped) break;
    }
}

void generate_rand(vector<int>& arr)
{
	static random_device rd;
	static mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 1000000);
	for (int i = 0; i < arr.size(); i++)
	{
        arr[i] = dist(gen);
	}
}

void generate_sorted(vector<int>& arr)
{
    for (int i = 0; i < arr.size(); i++) {
        arr[i] = i;
    }
}

void generate_rev(vector<int>& arr) 
{
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;
    }
}

void fill(vector<int>& arr, types type)
{
    switch (type)
    {
    case Random:
        generate_rand(arr);
        break;
    case Sorted:
        generate_sorted(arr);
        break;
    case Reverse:
        generate_rev(arr);
        break;
    }
}

vector<double> test(const vector<int>& data)
{
	vector<int> bubble = data;

    auto start_bubble = chrono::high_resolution_clock::now();
    bubbleSort(bubble);
    auto end_bubble = chrono::high_resolution_clock::now();
    double time_bubble = chrono::duration_cast<chrono::microseconds>(end_bubble - start_bubble).count();

	vector<int> merge;
	for (int x : data) merge.push_back(x);

    auto start_merge = chrono::high_resolution_clock::now();
    mergeSort(merge, 0, merge.size() - 1);
    auto end_merge = chrono::high_resolution_clock::now();
    double time_merge = chrono::duration_cast<chrono::microseconds>(end_merge - start_merge).count();

    list<int> l(data.begin(), data.end());

    auto start_list = chrono::high_resolution_clock::now();
    l.sort();
    auto end_list = chrono::high_resolution_clock::now();
    double time_list = chrono::duration_cast<chrono::microseconds>(end_list - start_list).count();

    return { time_bubble, time_merge, time_list };
}

void add_to_file(const vector<double>& res, int n, ofstream& file)
{
    file << n << ";";
    file << int(res[0]) << ";" << int(res[1]) << ";" << int(res[2]);
    file << "\n";
}

int main()
{
    int runs = 1000;
    vector<int> sizes = { 10,20,50,100,200,500,1000,2000,5000,10000 };

    vector<ofstream> files;
    files.emplace_back("results_sorted.csv");
    files.emplace_back("results_reverse.csv");
    files.emplace_back("results_random.csv");
    string header = "size;bubble;merge;list\n";
    for (auto& f : files) f << header;

    vector<types> type = { Sorted, Reverse, Random };
    for (auto Type : type)
    {
        for (int size : sizes)
        {
            vector<double> test_sum{ 0.0, 0.0, 0.0 };
            vector<int> data(size);
            for (int t = 0; t < runs; t++)
            {
                fill(data, Type);
                vector<double> res = test(data);
                test_sum[0] += res[0];
                test_sum[1] += res[1];
                test_sum[2] += res[2];
            }
            add_to_file({ test_sum[0] / runs, test_sum[1] / runs, test_sum[2] / runs }, size, files[Type]);
            cout << Type << " size = " << size << " done " << test_sum[0] / runs << " " << test_sum[1] / runs << " " << test_sum[2] / runs << endl;
        }
        files[Type].close();
    }
    return 0;
}
