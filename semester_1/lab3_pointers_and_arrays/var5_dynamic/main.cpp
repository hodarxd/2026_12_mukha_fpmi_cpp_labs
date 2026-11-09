#include <iostream>
#include <random>
#include <cmath>

void input_array(double *arr, int n)
{
    std::cout << "Input elements of array" << std::endl;
    for (int i = 0; i < n; i++)
    {
        std::cin >> arr[i];
    }
}

void input_array_random(double *arr, int n, std::mt19937 gen)
{
    double a, b;
    std::cout << "Input range from a to b" << std::endl;
    std::cin >> a >> b;
    std::uniform_real_distribution<double> dist(a, b);
    for (int i = 0; i < n; i++)
    {
        arr[i] = dist(gen);
    }
}

void output_array(double *arr, int length)
{
    std::cout << "Array: ";
    for (int i = 0; i < length; i++)
    {
        std::cout << arr[i] << '\t';
    }
    std::cout << std::endl;
}

bool is_target(double val)
{
    double ip = std::floor(val);
    return ip >= 0.0 && ip <= 10.0;
}

bool var_7(double *arr, int length)
{
    int count = 0;
    for (int i = 0; i < length; i++)
    {
        if (is_target(arr[i]))
        {
            count++;
        }
    }

    int max_even_indices = (length + 1) / 2;
    if (count > max_even_indices)
    {
        std::cout << "Cannot solve: too many elements for even indices!" << std::endl;
        return false;
    }

    if (count == 0)
    {
        return true;
    }

    int placed = 0;
    for (int i = 0; i < length; i++)
    {
        if (is_target(arr[i]))
        {
            double temp = arr[i];
            for (int j = i; j > placed; j--)
            {
                arr[j] = arr[j - 1];
            }
            arr[placed] = temp;
            placed++;
        }
    }

    for (int i = count - 1; i >= 1; i--)
    {
        double temp = arr[i];
        int target_pos = 2 * i;
        for (int j = i; j < target_pos; j++)
        {
            arr[j] = arr[j + 1];
        }
        arr[target_pos] = temp;
    }

    return true;
}

int main()
{
    std::mt19937 gen(45218965);
    int n;
    std::cout << "Input size of array" << std::endl;
    std::cin >> n;

    if (n <= 0)
    {
        std::cout << "Invalid size!" << std::endl;
        return 1;
    }

    double *arr = new double[n];

    std::cout << "How you want input array: 1 - by hands, 2 - random" << std::endl;
    int choise;
    std::cin >> choise;

    if (choise == 1)
    {
        input_array(arr, n);
    }
    else if (choise == 2)
    {
        input_array_random(arr, n, gen);
    }
    else
    {
        std::cout << "Try 1 or 2" << std::endl;
        delete[] arr;
        return 1;
    }

    std::cout << "\nBefore ";
    output_array(arr, n);

    bool success = var_7(arr, n);

    if (success)
    {
        std::cout << "After  ";
        output_array(arr, n);
    }

    delete[] arr;
    return 0;
}