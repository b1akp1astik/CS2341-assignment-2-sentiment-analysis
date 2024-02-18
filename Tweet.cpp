#include "Tweet.h"

//instructors and functions implemented

//could be better to put the tokenizing in a function instead of constructor

Tweet::Tweet()
    : tweetData{""}, sentiment{""}, id{""}, date{""}, query{""}, user{""}, theTweet{""}
{
}

Tweet::Tweet(DSString aTweet){
    tweetData = aTweet;
    tokenizeTweet(tweetData);
    // size_t index;

    // sentiment = aTweet.tokenize(',');
    // index = sentiment.length() + 1;

    // if((sentiment != "4") && (sentiment!="0")){
    //     id = sentiment;
    //     sentiment = "";
    // }
    // else{
    // aTweet = tweetParser(aTweet,index);
    // id = aTweet.tokenize(',');
    // }
    // index = id.length() + 1;

    // aTweet = tweetParser(aTweet,index);
    // date = aTweet.tokenize(',');
    // index = date.length() + 1;
    
    // aTweet = tweetParser(aTweet,index);
    // query = aTweet.tokenize(',');
    // index = query.length() + 1;

    // aTweet = tweetParser(aTweet,index);
    // user = aTweet.tokenize(',');
    // index = user.length() + 1;

    // aTweet = tweetParser(aTweet,index);
    // theTweet = aTweet;

}

void Tweet::setTweetData(DSString aTweet){
    tweetData = aTweet;
}

void Tweet::setSentiment(DSString theSentiment){
    sentiment = theSentiment;
}

DSString Tweet::tokenizeTweet(DSString aTweet){
     size_t index;

    sentiment = aTweet.tokenize(",");
    index = sentiment.length() + 1;

    if((sentiment != "4") && (sentiment!="0")){
        id = sentiment;
        sentiment = "";
    }
    else{
    aTweet = tweetParser(aTweet,index);
    id = aTweet.tokenize(",");
    }
    index = id.length() + 1;

    aTweet = tweetParser(aTweet,index);
    date = aTweet.tokenize(",");
    index = date.length() + 1;
    
    aTweet = tweetParser(aTweet,index);
    query = aTweet.tokenize(",");
    index = query.length() + 1;

    aTweet = tweetParser(aTweet,index);
    user = aTweet.tokenize(",");
    index = user.length() + 1;

    aTweet = tweetParser(aTweet,index);
    theTweet = aTweet;
}

DSString Tweet::tweetParser(DSString subtwt, size_t index){
    return subtwt.substring(index, subtwt.length());
}

