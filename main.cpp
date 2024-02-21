// initial commit for cloned repository
// repository cloned to genuse server 62
#include <iostream>
#include "SentimentClassifier.h"

int main(int argc, char **argv)
{
    std::cout << "I will be a sentiment analyzer!" << std::endl;
    
    if (argc > 1){
    // TODO: implement 5 command line args in following order:
    // 1. training data set filename - the file with the training tweets
    // 2. testing data set filename - tweets that your program will classify
    // 3. testing data set sentiment filename - the file with the classifications for the testing tweet data
    // 4. classifier results file name - see Output Files section below
    // 5. classifier accuracy and errors file name - see Output Files section below
    SentimentClassifier classifier;

    classifier.train(argv[1]);
    classifier.predict();
    classifier.evaluatePredictions();
    }
    else{std::cout << "please enter command line arguments\n";}

    return 0;
}