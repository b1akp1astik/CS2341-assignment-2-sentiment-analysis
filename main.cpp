// initial commit for cloned repository
// repository cloned to genuse server 62
#include <iostream>
#include "SentimentClassifier.h"

int main(int argc, char **argv)
{
    std::cout << "I will be a sentiment analyzer!" << std::endl;

    SentimentClassifier classifier;

    classifier.train();

    classifier.predict();
    classifier.evaluatePredictions();

    return 0;
}