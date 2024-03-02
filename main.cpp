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
        auto start = std::chrono::high_resolution_clock::now(); // delete

        classifier.train(argv[1]);

        auto end = std::chrono::high_resolution_clock::now(); // delete

        std::chrono::duration<double> duration = end - start; // delete

        std::cout << "Train took " << duration.count() << " seconds\n"; // delete
    }
    if (argc > 2)
    {
        auto start = std::chrono::high_resolution_clock::now(); // delete

        classifier.predict(argv[2]);

        auto end = std::chrono::high_resolution_clock::now(); // delete

        std::chrono::duration<double> duration = end - start; // delete

        std::cout << "Predict took " << duration.count() << " seconds\n"; // delete
    }
    if (argc > 3)
    {

        auto start = std::chrono::high_resolution_clock::now(); // delete

        classifier.evaluatePredictions(argv[3], argv[4], argv[5]);

        auto end = std::chrono::high_resolution_clock::now(); // delete

        std::chrono::duration<double> duration = end - start; // delete

        std::cout << "Evaluate took " << duration.count() << " seconds\n"; // delete
    }
    else
    {
        std::cout << "please enter command line arguments\n";
    }
    std::cout << "Analysis complete." << std::endl;
    return 0;
}