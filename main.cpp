// initial commit for cloned repository
// repository cloned to genuse server 62
#include <iostream>
#include "SentimentClassifier.h"
#include <chrono> // delete

int main(int argc, char **argv)
{
    std::cout << "I will be a sentiment analyzer!" << std::endl;

    SentimentClassifier classifier;
    if (argc > 1)
    {
        classifier.train(argv[1]);
    }
    if (argc > 2)
    {
        classifier.predict(argv[2]);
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