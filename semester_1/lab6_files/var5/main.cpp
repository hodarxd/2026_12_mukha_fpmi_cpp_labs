#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

std::vector<std::string> SplitWords(const std::string &s,
                                    const std::string &delimeters)
{
    std::vector<std::string> words;

    std::string::size_type beg_index = 0;
    size_t end_index = s.find_first_of(delimeters);

    while (beg_index != std::string::npos)
    {
        std::string word = s.substr(beg_index, end_index - beg_index);
        if (!word.empty())
        {
            words.push_back(word);
        }

        beg_index = s.find_first_not_of(delimeters, end_index);
        end_index = s.find_first_of(delimeters, beg_index);
    }

    return words;
}

int rim_to_norm(std::string s)
{
    int num = 0;
    std::vector<int> nums(s.size());
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] == 'I')
        {
            num += 1;
            nums[i] = 1;
        }
        else if (s[i] == 'V')
        {
            num += 5;
            nums[i] = 2;
        }
        else if (s[i] == 'X')
        {
            num += 10;
            nums[i] = 3;
        }
        else if (s[i] == 'L')
        {
            num += 50;
            nums[i] = 4;
        }
        else if (s[i] == 'C')
        {
            num += 100;
            nums[i] = 5;
        }
        else if (s[i] == 'D')
        {
            num += 500;
            nums[i] = 6;
        }
        else if (s[i] == 'M')
        {
            num += 1000;
            nums[i] = 7;
        }
    }
    for (size_t i = 0; i + 1 < s.size(); i++)
    {
        if (nums[i] - nums[i + 1] < 0)
        {
            if (nums[i] + nums[i + 1] == 12 || nums[i] + nums[i + 1] == 11)
            {
                num -= 200;
            }
            if (nums[i] + nums[i + 1] == 8 || nums[i] + nums[i + 1] == 7)
            {
                num -= 20;
            }
            if (nums[i] + nums[i + 1] == 4 || nums[i] + nums[i + 1] == 3)
            {
                num -= 2;
            }
        }
    }
    return num;
}

void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

std::string Timestamp()
{
    std::time_t t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm tm_utc{};
#if defined(_WIN32)
    gmtime_s(&tm_utc, &t);
#else
    gmtime_r(&t, &tm_utc);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_utc, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

void Log(std::ofstream &lout, const std::string &msg)
{
    lout << Timestamp() << " | " << msg << std::endl;
}

std::string Join(const std::vector<int> &v)
{
    std::ostringstream oss;
    for (size_t i = 0; i < v.size(); i++)
    {
        if (i)
            oss << " ";
        oss << v[i];
    }
    return oss.str();
}

int main()
{
    const std::string in_name = "input.txt";
    const std::string out_name = "output.txt";
    const std::string log_name = "log.txt";

    std::ofstream lout(log_name);
    if (!lout.is_open())
    {
        std::cerr << "Error: could not open log file " << log_name << std::endl;
        return 1;
    }

    Log(lout, "program started");
    Log(lout, "opening file \"" + in_name + "\"");
    std::ifstream fin(in_name);
    if (!fin.is_open())
    {
        Log(lout, "Error: could not open file \"" + in_name + "\"");
        Log(lout, "program ended with code 1");
        return 1;
    }
    if (fin.peek() == std::ifstream::traits_type::eof())
    {
        Log(lout, "Error: file \"" + in_name + "\" is empty");
        Log(lout, "program ended with code 1");
        return 1;
    }
    Log(lout, "file \"" + in_name + "\" has been opened successfully");

    Log(lout, "opening file \"" + out_name + "\"");
    std::ofstream fout(out_name);
    if (!fout.is_open())
    {
        Log(lout, "Error: could not open file \"" + out_name + "\"");
        Log(lout, "program ended with code 1");
        return 1;
    }
    Log(lout, "file \"" + out_name + "\" has been opened successfully");

    const std::string delimeters = " ";
    std::string str;
    int line_no = 0;

    Log(lout, "reading lines from \"" + in_name + "\"");
    while (std::getline(fin, str))
    {
        ++line_no;
        const std::string prefix = "line " + std::to_string(line_no) + ": ";
        Log(lout, prefix + "got line: " + str);

        std::vector<std::string> vs = SplitWords(str, delimeters);
        if (vs.empty())
        {
            Log(lout, prefix + "warning: no words found, line skipped");
            continue;
        }

        int length = static_cast<int>(vs.size());
        std::vector<int> nums(length);
        for (int i = 0; i < length; i++)
        {
            nums[i] = rim_to_norm(vs[i]);
            if (nums[i] == 0)
            {
                Log(lout, prefix + "warning: \"" + vs[i] + "\" is not a valid roman number (got 0)");
            }
        }
        Log(lout, prefix + "Roman to normal: " + Join(nums));

        int sum = 0;
        int min_el = nums[0], min_ind = 0;
        int max_el = nums[0], max_ind = 0;
        for (int i = 0; i < length; ++i)
        {
            if (nums[i] % 2 == 0)
            {
                sum += nums[i];
            }
            if (max_el < nums[i])
            {
                max_el = nums[i];
                max_ind = i;
            }
            if (min_el > nums[i])
            {
                min_el = nums[i];
                min_ind = i;
            }
        }
        Log(lout, prefix + "Sum: " + std::to_string(sum));
        Log(lout, prefix + "Min: " + std::to_string(min_el) + " (index " + std::to_string(min_ind) +
                      "), Max: " + std::to_string(max_el) + " (index " + std::to_string(max_ind) + ")");

        swap(nums[min_ind], nums[max_ind]);
        Log(lout, prefix + "Changed array: " + Join(nums));

        for (int i = 0; i < length; i++)
        {
            fout << nums[i] << " ";
        }
        fout << std::endl;
        Log(lout, prefix + "result written to \"" + out_name + "\"");
    }

    Log(lout, "processed lines: " + std::to_string(line_no));
    Log(lout, "program ended with code 0");
    return 0;
}