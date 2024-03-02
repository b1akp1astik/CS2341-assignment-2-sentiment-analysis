#include "SentimentClassifier.h"

/// @brief constructor, reads in stop words and saves them to vector
SentimentClassifier::SentimentClassifier()
{
    std::ifstream in;
    char buffer[2000];
    DSString file = "data/stopwords.txt";

    // opens external file to input stream
    in.open(file.string());

    // checks if file opened succesffully
    if (!in.is_open())
    {
        std::cout << "Error reading file\n";
    }
    // saves input file line by line to char array buffer and converts to DSString vector
    while (in.getline(buffer, 2000))
    {
        stopWords.push_back(buffer);
    }

    // closes input file
    in.close();
    // sorts stopwords vector using std::sort
    std::sort(stopWords.begin(), stopWords.end());
}

/// @brief training function, reads in external train file and creates vector of sentiment assigned words
/// @param testFile filename of .csv to read in for traing
void SentimentClassifier::train(DSString testFile)
{
    readFile(testFile);
    createTweets();
    size_t index;
    // iterates through all tweets made from external file
    for (size_t i = 0; i < tweets.size(); i++)
    { // for each tweet iterates through each word in tweet
        for (size_t j = 0; j < tweets.at(i).getWordCount(); j++)
        { // std linear search to check if word has been added to words vector yet
            auto it = std::find(words.begin(), words.end(), tweets.at(i).getWordAt(j));
            index = std::distance(words.begin(), it);
            // if word already present
            if (it != words.end())
            { // increments count of word
                words.at(index)++;
                // checks if good or bad sentiment tweet
                if (tweets.at(i).isGood())
                { // if good increments good count
                    words.at(index).plusGood();
                }
                else
                { // if not good increments bad count
                    words.at(index).plusBad();
                }
            }
            // if new word adds to vector and increments good/bad count accordingly
            else
            {
                words.push_back(tweets.at(i).getWordAt(j));
                if (tweets.at(i).isGood())
                {
                    words.back().plusGood();
                }
                else
                {
                    words.back().plusBad();
                }
            }
        }
    }
    // sorts words vector then loops through stop words vector and linear searches words for
    // each stop word and deletes if found
    std::sort(words.begin(), words.end());
    for (size_t i = 0; i < stopWords.size(); i++)
    {
        auto it = std::find(words.begin(), words.end(), stopWords.at(i));
        if (it != words.end())
        {
            words.erase(it);
        }
    }
    // loops through words and assigns each a sentiment
    for (size_t i = 0; i < words.size(); i++)
    {
        words.at(i).setSentiment();
    }
    wordChecker(); // testing function delete
}

/// @brief predicting function, reads external file of sentiment unknown tweets and determines their
/// sentiment from words vector
/// @param testFile DSString filename of external sentimentless tweets
void SentimentClassifier::predict(DSString testFile)
{
    readFile(testFile);
    createTweets();
    size_t index = 0;
    // loops through each tweet
    for (size_t i = 0; i < tweets.size(); i++)
    {
        size_t goodCounter = 0;
        size_t badCounter = 0;
        // loops through each word of current tweet
        for (size_t j = 0; j < tweets.at(i).getWordCount(); j++)
        { // std linear search to check if current word matches a word in word vector
            auto it = std::find(words.begin(), words.end(), tweets.at(i).getWordAt(j));
            index = std::distance(words.begin(), it);
            // if word found checks known sentiment and increments the appropriate counter
            if (it != words.end())
            {
                if (words.at(index).getSentiment() == 4)
                {
                    goodCounter++;
                }
                else
                {
                    badCounter++;
                }
            }
        }
        // assigns tweet a sentiment based on amount of good or bad words
        if (goodCounter < badCounter)
        {
            tweets.at(i).setSentiment("0");
        }
        else
        {
            tweets.at(i).setSentiment("4");
        }
    }
}

/// @brief function to evaluate my predictions, takes in file of tweet truths to compare predictions
/// then creates two files with evaluation of performance
/// @param evalFile DSString filename of tweet truth file
/// @param outFile1 DSString file name to print predictions
/// @param outFile2 DSString file name to print evaluation
void SentimentClassifier::evaluatePredictions(DSString evalFile, DSString outFile1, DSString outFile2)
{
    readFile(evalFile);
    createTweetTruths();
    writeToFilePredictions(outFile1);
    float correctCounter = tweets.size();
    std::sort(tweets.begin(), tweets.end());
    std::sort(truths.begin(), truths.end());

    // loops through tweets vector
    for (size_t i = 0; i < tweets.size(); i++)
    { // if id's match but sentiments do not match
        if ((tweets.at(i).getID() == truths.at(i).getID()) && tweets.at(i).getSentiment() != truths.at(i).getSentiment())
        {
            --correctCounter;
        }
    }
    float accuracy = correctCounter / tweets.size();
    writeToFileEvaluation(outFile2, accuracy);
    writeToFileTweetCheck(); // testing function delete
}

/// @brief function to create a vector of tweets
void SentimentClassifier::createTweets()
{
    tweets.clear();
    // loops through each line of input file minus the label at line 1
    // saves to vector and tokenizes words of tweet
    for (size_t i = 1; i < fileInput.size(); i++)
    {
        tweets.push_back(fileInput.at(i));
        tweets.at(i - 1).tokenizeWords();
    }
}

/// @brief create vector of tweet truths
void SentimentClassifier::createTweetTruths()
{
    truths.clear();
    // loops through each line of input file minus label at line 1
    // saves to truths vector
    for (size_t i = 1; i < fileInput.size(); i++)
    {
        truths.push_back(fileInput.at(i));
    }
}

/// @brief function that reads in from external file and saves to vector
/// @param fileName dsstring name of file to read in
void SentimentClassifier::readFile(DSString fileName)
{
    std::ifstream in;
    char buffer[2000];
    fileInput.clear();

    // opens external file to input stream
    in.open(fileName.string());

    // checks if file opened succesffully
    if (!in.is_open())
    {
        std::cout << "Error reading file\n";
    }
    // saves input file line by line to char array buffer and converts to DSString vector
    while (in.getline(buffer, 2000))
    {
        fileInput.push_back(buffer);
    }

    // closes input file
    in.close();
}

/// @brief function that writes predictions to external file
/// @param fileName dsstring name of file to write to
void SentimentClassifier::writeToFilePredictions(DSString fileName)
{
    std::ofstream out;

    // opens external file to output stream
    out.open(fileName.string());

    // checks if file open success
    if (!out.is_open())
    {
        std::cout << "Error opening file\n";
    }

    // loops through tweets vector and prints sentiment and id
    out << "Sentiment,id\n";
    for (size_t i = 0; i < tweets.size(); i++)
    {
        out << tweets.at(i).getSentiment() << "," << tweets.at(i).getID() << "\n";
    }
    out.close();
}

/// @brief function to write evaluation to external file
/// @param fileName dsstring name of file to write to
/// @param accuracy float of prediction accuracy
void SentimentClassifier::writeToFileEvaluation(DSString fileName, float accuracy)
{
    std::ofstream out;

    // opens external file to output stream
    out.open(fileName.string());

    // checks if file opened succesfully
    if (!out.is_open())
    {
        std::cout << "Error opening file\n";
    }

    // loops through tweets vector and prints inccorrect predictions (id match but not sentiment match)
    out << std::fixed << std::setprecision(3) << accuracy << "\n";
    for (size_t i = 0; i < tweets.size(); i++)
    {
        if ((tweets.at(i).getID() == truths.at(i).getID()) && tweets.at(i).getSentiment() != truths.at(i).getSentiment())
        {
            out << tweets.at(i).getSentiment() << ", " << truths.at(i).getSentiment() << ", " << tweets.at(i).getID() << "\n";
        }
    }
    out.close();
}

/// @brief testing function that creates external file showing predictions, truths, and the sentiment
// of words contained
void SentimentClassifier::writeToFileTweetCheck()
{
    std::ofstream out;
    DSString file = "data/TweetCheck.txt";

    out.open(file.string());

    if (!out.is_open())
    {
        std::cout << "Error opening file\n";
    }

    out << "My prediction,Truth,id,words,word values\n";
    // loops through tweets vector
    for (size_t i = 0; i < tweets.size(); i++)
    {
        if ((tweets.at(i) == truths.at(i)) && tweets.at(i).getSentiment() != truths.at(i).getSentiment())
        {
            out << tweets.at(i).getSentiment() << ", " << truths.at(i).getSentiment() << ", " << tweets.at(i).getID() << ", " << tweets.at(i).getTheTweet() << "\n";
            out << "word data for: " << tweets.at(i).getWordCount() << "words: ";
            // loops through words of tweet
            for (size_t j = 0; j < tweets.at(i).getWordCount(); j++)
            {
                size_t index = 0;

                Word searchTerm(tweets.at(i).getWordAt(j));
                // checks if word is in words data base
                auto it = std::lower_bound(words.begin(), words.end(), searchTerm);
                if (it != words.end() && *it == searchTerm)
                {
                    index = std::distance(words.begin(), it);
                    out << words.at(index).getSentiment() << ", ";
                }
                else
                {
                    out << "noVal, ";
                }
            }
            out << "\n";
        }
    }
    out.close();
}

/// @brief additional testing function that prints words, sentiments, and appearances
void SentimentClassifier::wordChecker()
{
    std::ofstream out;

    out.open("data/words.txt");

    if (!out.is_open())
    {
        std::cout << "Error opening file\n";
    }
    out << words.size() << " words across " << tweets.size() << " tweets\n";
    for (size_t i = 0; i < words.size(); i++)
    {
        if (words.at(i).getCount() == 1)
            out << "\"" << words.at(i).getWord() << "\" appeared " << words.at(i).getCount() << " times. Sentiment is: " << words.at(i).getSentiment() << " from " << words.at(i).getGood() << " good tweets and " << words.at(i).getBad() << " bad tweets."
                << "\n";
    }
}