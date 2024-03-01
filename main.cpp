// initial commit for cloned repository
// repository cloned to genuse server 62
#include <iostream>
#include "SentimentClassifier.h"
#include <chrono>

int main(int argc, char **argv)
{
    std::cout << "I will be a sentiment analyzer!" << std::endl;

    // TODO: implement 5 command line args in following order:
    // 1. training data set filename - the file with the training tweets
    // 2. testing data set filename - tweets that your program will classify
    // 3. testing data set sentiment filename - the file with the classifications for the testing tweet data
    // 4. classifier results file name - see Output Files section below
    // 5. classifier accuracy and errors file name - see Output Files section below
    SentimentClassifier classifier;
    // TODO: implement stemming
    if (argc > 1)
    {
        auto start = std::chrono::high_resolution_clock::now();

        classifier.train(argv[1]);

        auto end = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> duration = end - start;

        std::cout << "Train took " << duration.count() << " seconds\n";
    }
    if (argc > 2)
    {
        auto start = std::chrono::high_resolution_clock::now();

        classifier.predict(argv[2]);

        auto end = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> duration = end - start;

        std::cout << "Predict took " << duration.count() << " seconds\n";
    }
    if (argc > 3)
    {
        classifier.evaluatePredictions(argv[3], argv[4], argv[5]);
    }
    else
    {
        std::cout << "please enter command line arguments\n";
    }
    std::cout << "Analysis complete." << std::endl;
    return 0;
}