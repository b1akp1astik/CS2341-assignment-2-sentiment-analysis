#include "Tweet.h"

// instructors and functions implemented
/// @brief default constructor, O(1) complexity
Tweet::Tweet()
    : tweetData{""}, sentiment{""}, id{""}, date{""}, query{""}, user{""}, theTweet{""}
{
}
/// @brief constructor that takes a dsstring of tweet and parses out the data into different variables, O(n*m) complexity
// where n*m is the complexity of tokenize and tokenize tweet 2(n*m) = O(n*m)
Tweet::Tweet(DSString aTweet)
{
    tweetData = aTweet;
    // checks if full tweet or only id and sentiment for predict function of analysis
    if (tweetData.length() < 13)
    {
        sentiment = aTweet.tokenize(",");
        id = aTweet.tokenize("\0");
    }
    else
    {
        tokenizeTweet(tweetData);
    }
}

/// @brief == overide that compares tweet ids to confirm if same tweet,  O(1) complexity
bool Tweet::operator==(const Tweet &rhs) const
{
    if (id == rhs.id)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief != overide that compares tweet ids, O(1) complexity
bool Tweet::operator!=(const Tweet &rhs) const
{
    if (id != rhs.id)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief < overide that compares tweet ids, O(1) complexity
bool Tweet::operator<(const Tweet &rhs) const
{
    if (id < rhs.id)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief setter for vriable tweetdata, O(1) complexity
void Tweet::setTweetData(DSString aTweet)
{
    tweetData = aTweet;
}
/// @brief setter for tweet sentiment, O(1) complexity
void Tweet::setSentiment(DSString theSentiment)
{
    sentiment = theSentiment;
}
/// @brief returns sentiment, O(1) complexity
DSString Tweet::getSentiment() const
{
    return sentiment;
}
/// @brief checks if sentiment is good, O(1) complexity
bool Tweet::isGood() const
{
    if (getSentiment() == "4")
    {
        return true;
    }
    else
    {
        return false;
    }
}
/// @brief returns tweet id, O(1) complexity
DSString Tweet::getID() const
{
    return id;
}
/// @brief returns tweet text, O(1) complexity
DSString Tweet::getTheTweet() const
{
    return theTweet;
}
/// @brief returns word from word vector at passed index, O(1) complexity
DSString Tweet::getWordAt(size_t index)
{
    return words.at(index);
}
/// @brief returns size of word vector, O(1) complexity
size_t Tweet::getWordCount() const
{
    return words.size();
}

/// @brief parses out tweet data using DSString tokenize function into individual categories, O(n*m) complexity
/// where n*m is complexity of tokenize function 
void Tweet::tokenizeTweet(DSString aTweet)
{

    sentiment = aTweet.tokenize(",");

    // checks if sentiment is present for predict function of analysis
    if ((sentiment != "4") && (sentiment != "0"))
    {
        id = sentiment;
        sentiment = "";
    }
    else
    {
        id = aTweet.tokenize(",");
    }
    date = aTweet.tokenize(",");

    query = aTweet.tokenize(",");

    user = aTweet.tokenize(",");

    theTweet = aTweet.tokenize("\0");
}
/// @brief breaks tweet text into a vector of words, sets to lowercase, and removes any special characters, O(n + w^2*m) complexity,
/// where n is length of tweet in first loop and w is length of words vector for loop with find and m is the length of each word for stem
void Tweet::tokenizeWords()
{

    DSString text = theTweet;
    text = text.toLower();
    text = text.stripRepeatChars();
    size_t start;
    size_t stop;

    for (size_t i = 0; i < text.length(); i++)
    { // checks if char is a special character
        if (text[i] > 96 && text[i] < 123)
        {
            start = i;
            stop = 0;
            while (text[i] > 96 && text[i] < 123)
            {
                i++;
                stop++;
            } // checks if special character is an ' and cuts it out but continues to make a word from it
            if (text[i] == 39)
            { // dsstring up to the '
                DSString temp = text.substring(start, stop);
                i++;
                start = i;
                stop = 0;
                while (text[i] > 96 && text[i] < 123)
                {
                    i++;
                    stop++;
                } // concatenates the rest of the word post ' on to temp dsstring and adds to word vector
                words.push_back(temp += text.substring(start, stop));
            }
            else
            { // creates substring from the start and stop point of the non special characters and adds to word vector
                words.push_back(text.substring(start, stop));
            }
        }
    }
    size_t counter = words.size();
    for (size_t i = 1; i < counter; i++){
        DSString phrase = words.at(i-1) + " ";
        phrase += words.at(i);
        words.push_back(phrase);
        // DSString phrase = words.at(i-1);
        // for(size_t j = i; j < counter; j++){
        //     phrase += " ";
        //     phrase += words.at(j);
        //     words.push_back(phrase);
        // }
        }

    // iterator loop that stems trims and removes any duplicate words in vector of tweets words
    for (auto it = words.begin(); it != words.end();)
    {
        DSString current = *it;
        std::string temp = current.string();
        Porter2Stemmer::trim(temp);
        Porter2Stemmer::stem(temp);
        *it = temp;
        if (std::find(words.begin(), it, *it) != it)
        {
            it = words.erase(it);
        }
        else
        {
            ++it;
        }
    }
}
