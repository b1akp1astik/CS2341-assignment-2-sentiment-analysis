#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include <vector>

#include "DSString.h"
#include "Tweet.h"
#include "porter2_stemmer.h"

using namespace std;

/* TODO: This file is a start to test your DSString class. Add more tests and add code to check if the results are correct. */

int main()
{
    DSString myString = "Hello, World!";
    std::cout << myString << "\n";

    // this uses the one argument constructor in DSString and then the inherited operator=
    myString = "Good bye!";
    std::cout << myString << "\n";

    std::cout << "substr: " << myString.substring(5, 3) << "\n";

    // test some operators (=, ==, [])
    DSString a = "test";
    DSString b;
    b = a;

    std::cout << std::boolalpha;
    std::cout << (a == b) << "\n";

    b[0] = 'T';
    std::cout << "a is now: " << a << "\n";
    std::cout << (a == b) << "\n";

    // use initialization list
    std::vector<DSString> strings = {
        DSString("bb"),
        DSString("aaa"),
        DSString("ddd"),
        DSString("ee"),
        DSString("ccc")};

    // find strings
    for (const auto &s : strings)
        std::cout
            << s << "\n";

    // find implements linear search
    std::cout << "found ddd: " << (std::find(strings.begin(), strings.end(), DSString("ddd")) != strings.end()) << "\n";
    std::cout << "found z: " << (std::find(strings.begin(), strings.end(), DSString("z")) != strings.end()) << "\n";

    // sorting using the STL (note thus needs operator= and operator<)
    std::sort(strings.begin(), strings.end());

    for (const auto &s : strings)
        std::cout
            << s << "\n";

    // the data structure is sorted. Now we can do more efficient search using STL binary search
    std::cout << "found ddd: " << binary_search(strings.begin(), strings.end(), DSString("ddd")) << "\n";
    std::cout << "found z: " << binary_search(strings.begin(), strings.end(), DSString("z")) << "\n";

    // test c_str function
    DSString s = "I will be a char";
    char *charTest;
    charTest = s.c_str();
    std::cout << "DSString: " << s << " is the same as char*: " << charTest << "\n";

    // test string function
    myString = "I will be a string";
    std::string str;
    str = myString.string();
    std::cout << "DSString: " << myString << " is the same as standard string: " << str << "\n";

    // test string constructor
    std::string stdString = "I used to be a standard string";
    DSString stringTest(stdString);

    std::cout << "Printing a standard string: " << stdString << "\n";
    std::cout << "Printing a DSString: " << stringTest << "\n";

    // create variables to test i/o
    std::ifstream in;
    char buffer[2000];
    DSString fileName;
    std::vector<DSString> fileInput;

    fileName = "data/test.txt";

    // opens external file to input stream
    in.open(fileName.string());

    // checks if file opened succesffully
    if (!in.is_open())
    {
        std::cout << "Error reading file\n";
        return 1;
    }
    // saves input file line by line to string row and converts to DSString vector
    while (in.getline(buffer, 2000))
    {
        fileInput.push_back(buffer);
    }

    // closes input file
    in.close();

    // prints DSString of input file
    for (size_t i = 0; i < fileInput.size(); i++)
    {
        std::cout << fileInput.at(i) << "\n";
    }

    // testing tokenize function
    DSString token = fileInput.at(0).tokenize(",");
    std::cout << token << " came from: " << fileInput[0] << "\n";

    // testing operator overloads
    DSString x = "x";
    DSString y = "y";

    std::cout << "x is " << x << " and y is " << y << "/n";
    std::cout << x << " == " << y << " is " << (x == y) << "/n";

    std::cout << "x is " << x << " and y is " << y << "/n";
    std::cout << x << " != " << y << " is " << (x != y) << "/n";

    // testing != function
    bool tester;

    tester = (x != y);
    cout << tester << "\n";
    tester = (x == y);
    cout << tester << "\n";
    x = "y";
    tester = (x != y);
    cout << tester << "\n";
    tester = (x == y);
    cout << tester << "\n";

    // testing Tweet single parameter constructor
    Tweet myTweet(fileInput.at(1));

    Tweet meother(fileInput.at(3));

    // testing vector of tweets
    std::vector<Tweet> tweets;

    for (size_t i = 0; i < fileInput.size(); i++)
    {
        tweets.push_back(fileInput.at(i));
    }

    // testnig updated tokenize and find functions
    DSString token = fileInput.at(0).tokenize(",");
    std::cout << token << " came from: " << fileInput[0] << "\n";
    DSString token2 = fileInput.at(0).tokenize(",");
    // std::cout << token2 << " came from: " << fileInput[0] << "\n";

    // testing tweet changes
    std::vector<Tweet> tweetsList;
    for (size_t i = 1; i < fileInput.size(); i++)
    {
        tweetsList.push_back(fileInput.at(i));
    }
    // test tokenize words function
    tweetsList.at(0).tokenizeWords();
    // testing is good function
    cout << tweetsList.at(0).isGood() << endl;

    // testing porter2 stemmer, code taken from porter2 github
    std::ifstream in2{"diffs.txt"};
    std::string to_stem;
    std::string stemmed;
    bool mistake = false;
    while (in2 >> to_stem >> stemmed)
    {
        std::string orig = to_stem;
        Porter2Stemmer::trim(to_stem);
        Porter2Stemmer::stem(to_stem);
        if (to_stem != stemmed)
        {
            std::cout << "  incorrect!" << std::endl
                      << std::endl
                      << "to stem:  " << orig << std::endl
                      << "stemmed:  " << to_stem << std::endl
                      << "expected: " << stemmed << std::endl;
            mistake = true;
        }
    }

    if (!mistake)
        std::cout << "Passed all tests!" << std::endl;

    return 0;
}
