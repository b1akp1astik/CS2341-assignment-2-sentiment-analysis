#include "Tweet.h"

// instructors and functions implemented
// default constructor
Tweet::Tweet()
    : tweetData{""}, sentiment{""}, id{""}, date{""}, query{""}, user{""}, theTweet{""}
{
}
// constructor that takes a dsstring of tweet and parses out the data into different variables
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

// == overide that compares tweet ids to confirm if same tweet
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
// != overide that compares tweet ids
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
// < overide that compares tweet ids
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
// setter for vriable tweetdata
void Tweet::setTweetData(DSString aTweet)
{
    tweetData = aTweet;
}
// setter for tweet sentiment
void Tweet::setSentiment(DSString theSentiment)
{
    sentiment = theSentiment;
}
// returns sentiment
DSString Tweet::getSentiment() const
{
    return sentiment;
}
// checks if sentiment is good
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
// returns tweet id
DSString Tweet::getID() const
{
    return id;
}
// returns tweet text
DSString Tweet::getTheTweet() const
{
    return theTweet;
}
// returns word from word vector at passed index
DSString Tweet::getWordAt(size_t index)
{
    return words.at(index);
}
// returns size of word vector
size_t Tweet::getWordCount() const
{
    return words.size();
}

// parses out tweet data using DSString tokenize function into individual categories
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
// breaks tweet text into a vector of words, sets to lowercase, and removes any special characters
void Tweet::tokenizeWords()
{

    DSString text = theTweet;
    text = text.toLower();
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
                while (text[i] > 96 && text[i] < 123)
                {
                    i++;
                    stop++;
                } // concatenates the rest of the word post ' on to temp dsstring and adds to word vector
                words.push_back(temp + text.substring(start, stop));
            }
            else
            { // creates substring from the start and stop point of the non special characters and adds to word vector
                words.push_back(text.substring(start, stop));
            }
        }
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
