/*
Author: Sarvan Yaduvanshi
Created : 2026-11-27 20:10:33
*/

/*
 * ============================================================================
 *  355. Design Twitter
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 355
 *  Difficulty : Medium
 *  Topics     : Hash Table, Linked List, Design, Heap (Priority Queue)
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Twitter
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Design a simplified version of Twitter where users can post tweets,
 *  follow/unfollow another user, and is able to see the 10 most recent
 *  tweets in the user's news feed.
 *
 *  Implement the Twitter class:
 *
 *      - Twitter()
 *            Initializes your twitter object.
 *
 *      - void postTweet(int userId, int tweetId)
 *            Composes a new tweet with ID tweetId by the user userId. Each
 *            call to this function will be made with a unique tweetId.
 *
 *      - List<Integer> getNewsFeed(int userId)
 *            Retrieves the 10 most recent tweet IDs in the user's news
 *            feed. Each item in the news feed must be posted by users who
 *            the user followed or by the user themself. Tweets must be
 *            ordered from most recent to least recent.
 *
 *      - void follow(int followerId, int followeeId)
 *            The user with ID followerId started following the user with
 *            ID followeeId.
 *
 *      - void unfollow(int followerId, int followeeId)
 *            The user with ID followerId started unfollowing the user with
 *            ID followeeId.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      Input
 *      ["Twitter", "postTweet", "getNewsFeed", "follow", "postTweet",
 *       "getNewsFeed", "unfollow", "getNewsFeed"]
 *      [[], [1, 5], [1], [1, 2], [2, 6], [1], [1, 2], [1]]
 *
 *      Output
 *      [null, null, [5], null, null, [6, 5], null, [5]]
 *
 *  Explanation:
 *      Twitter twitter = new Twitter();
 *      twitter.postTweet(1, 5);
 *          // User 1 posts a new tweet (id = 5).
 *      twitter.getNewsFeed(1);
 *          // User 1's news feed should return a list with 1 tweet id
 *          // -> [5]. return [5]
 *      twitter.follow(1, 2);
 *          // User 1 follows user 2.
 *      twitter.postTweet(2, 6);
 *          // User 2 posts a new tweet (id = 6).
 *      twitter.getNewsFeed(1);
 *          // User 1's news feed should return a list with 2 tweet ids
 *          // -> [6, 5]. Tweet id 6 should precede tweet id 5 because it
 *          // is posted after tweet id 5.
 *      twitter.unfollow(1, 2);
 *          // User 1 unfollows user 2.
 *      twitter.getNewsFeed(1);
 *          // User 1's news feed should return a list with 1 tweet id
 *          // -> [5], since user 1 is no longer following user 2.
 *
 * ----------------------------------------------------------------------------
 *  Picture (who posted what, newest on the LEFT):
 *
 *      postTweet(1,5)  :  user1 tweets = [5]
 *      getNewsFeed(1)  :  sees user1 only        -> [5]
 *      follow(1,2)     :  user1 follows {2}
 *      postTweet(2,6)  :  user2 tweets = [6]
 *      getNewsFeed(1)  :  merge user1 [5] + user2 [6], newest first
 *                                                -> [6, 5]
 *      unfollow(1,2)   :  user1 follows {}
 *      getNewsFeed(1)  :  sees user1 only        -> [5]
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - 1 <= userId, followerId, followeeId <= 500
 *      - 0 <= tweetId <= 10^4
 *      - All the tweets have unique IDs.
 *      - At most 3 * 10^4 calls will be made to postTweet, getNewsFeed,
 *        follow, and unfollow.
 *      - A user cannot follow himself.
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;


/*
// Approach 1: Use a vector to store tweets and an unordered_map to store follow relationships.
class Twitter {
private:
	// Tweet structure to hold userId and tweetId
	struct Tweet {
		int userId;  // ID of the user who posted the tweet
		int tweetId; // ID of the tweet
	};

	vector<Tweet> tweets;  // Vector to store all tweets in the order they were posted

	// Map to store the follow relationships: key = userId, value = set of followeeIds
	unordered_map<int, unordered_set<int>> followList;

public:
	Twitter() {}

	// Post a new tweet by a user
	// Time Complexity: O(1) - Constant time to add a tweet to the vector
	// Space Complexity: O(1) - Constant space for the tweet structure
	void postTweet(int userId, int tweetId) {
		// Add the new tweet to the tweets vector
        tweets.emplace_back(userId, tweetId);
	}

	// Get the 10 most recent tweets for a user, including their own tweets and those of users they follow
	// Time Complexity: O(N) - Linear time to iterate through the tweets vector
	// Space Complexity: O(1) - Constant space for the result vector (at most 10 tweets)
	vector<int> getNewsFeed(const int userId) {
        vector<int> ans;
		const int n = static_cast<int>(tweets.size());

		// Iterate through the tweets in reverse order (from most recent to oldest) and
		// collect up to 10 tweets that belong to the user or users they follow
		for (int i = n - 1; i >= 0 && (int)ans.size() < 10; i--){
			const int owner = tweets[i].userId;     // Get the userId of the tweet owner

			// Check if the tweet belongs to the user or a user they follow, and add it to the result if so
			if (owner == userId || followList[userId].contains(owner))
				ans.emplace_back(tweets[i].tweetId);
		}

		return ans;
	}

	// Follow a user
    // Time Complexity: O(1) - Constant time to insert into the unordered_set
	// Space Complexity: O(1) - Constant space for the unordered_set (average case)
	void follow(const int followerId, const int followeeId) {
		// A user cannot follow themselves, so we skip if followerId equals followeeId
        if (followerId == followeeId)
        	return;

		// Add the followeeId to the follower's follow list
		followList[followerId].insert(followeeId);
	}

	// Unfollow a user
    // Time Complexity: O(1) - Constant time to erase from the unordered_set
	// Space Complexity: O(1) - Constant space for the unordered_set (average case
	void unfollow(const int followerId, const int followeeId) {
		// A user cannot unfollow themselves, so we skip if followerId equals followeeId
        followList[followerId].erase(followeeId);
	}
};
*/


// Approach 2: Use a priority queue to efficiently retrieve the 10 most recent tweets for a user.
class Twitter {
private:
	// Tweet structure to hold tweetId and timestamp
    struct Tweet {
        int tweetId;  // ID of the tweet
        int time;     // Timestamp to track the order of tweets (used for sorting)
    };

	// Entry structure to hold the time, userId, and index of a tweet in the user's tweet list
    struct Entry {
        int time;   // Timestamp of the tweet (used for sorting)
        int userId; // ID of the user who posted the tweet
        int index;  // Index of the tweet in the user's tweet list (used to retrieve the next tweet)
    };

	// Custom comparator for the priority queue to sort tweets by time in descending order (newest first)
    struct Compare {
        bool operator()(const Entry& a, const Entry& b) const {
            return a.time < b.time;
        }
    };

	// Data structures to store tweets and follow relationships
    // tweets: maps userId to a vector of their tweets (each tweet has a tweetId and timestamp)
    // followList: maps userId to a set of userIds they follow
	unordered_map<int, vector<Tweet>> tweets;
    unordered_map<int, unordered_set<int>> followList;

    int timestamp = 0; // Global timestamp to track the order of tweets (incremented with each new tweet)

public:
    Twitter() {}

	// Post a new tweet by a user
	// Time Complexity: O(1) - Constant time to add a tweet to the user's tweet list
	// Space Complexity: O(1) - Constant space for the tweet structure
    void postTweet(const int userId, const int tweetId) {
    	// Add the new tweet to the user's tweet list with the current timestamp and increment the timestamp for the next tweet
        tweets[userId].push_back({tweetId, timestamp++});
    }

	// Get the 10 most recent tweets for a user, including their own tweets and those of users they follow
	// Time Complexity: O(F log F + 10 log F) - F is the number of followees (including the user themselves)
    // Space Complexity: O(F) - Space for the priority queue (F is the number of followees)
    vector<int> getNewsFeed(const int userId) {
        vector<int> ans;

    	// Use a priority queue (max-heap) to efficiently retrieve the 10 most recent tweets from the user and their followees
        priority_queue<Entry, vector<Entry>, Compare> pq;

        // Add the user themselves.
        // This ensures they see their own tweets.
        followList[userId].insert(userId);

        // Step 1: Add the newest tweet from each relevant user.
        for (int followee : followList[userId]) {
        	// If the followee has no tweets, skip them.
            if (tweets[followee].empty())
                continue;

        	// Get the index of the newest tweet for this followee (the last tweet in their vector) and push it onto the priority queue.
            const int index = tweets[followee].size() - 1;

        	// Push the newest tweet onto the priority queue with its timestamp, userId, and index.
            pq.push({
                tweets[followee][index].time,
                followee,
                index
            });
        }

        // Step 2: Extract the newest tweets.
        while (!pq.empty() && ans.size() < 10) {
            const Entry curr = pq.top();
            pq.pop();

            int user = curr.userId;
            int idx = curr.index;

            // Add the current newest tweet.
            ans.push_back(tweets[user][idx].tweetId);

            // Step 3: Add the previous tweet from this user.
            if (idx > 0) {
                int prev = idx - 1;

                pq.push({
                    tweets[user][prev].time,
                    user,
                    prev
                });
            }
        }

        return ans;
    }

	// Follow a user
	// Time Complexity: O(1) - Constant time to insert into the unordered_set
	// Space Complexity: O(1) - Constant space for the unordered_set (average case)
    void follow(const int followerId, const int followeeId) {
    	// A user cannot follow themselves, so we skip if followerId equals followeeId
        if (followerId == followeeId)
            return;

    	// Add the followeeId to the follower's follow list
        followList[followerId].insert(followeeId);
    }

	// Unfollow a user
	// Time Complexity: O(1) - Constant time to erase from the unordered_set
	// Space Complexity: O(1) - Constant space for the unordered_set (average case)
    void unfollow(const int followerId, const int followeeId) {
    	// A user cannot unfollow themselves, so we skip if followerId equals followeeId
        if (followerId == followeeId)
            return;

    	// Remove the followeeId from the follower's follow list
        followList[followerId].erase(followeeId);
    }
};

static void solve(){
	int operationCount;

	// Input format:
	// operationCount
	// postTweet userId tweetId
	// getNewsFeed userId
	// follow followerId followeeId
	// unfollow followerId followeeId
	if (!(cin >> operationCount))
		return;

	Twitter twitter;
	vector<string> results;

	for (int operation = 0; operation < operationCount; ++operation) {
		string command;
		cin >> command;

		if (command == "postTweet") {
			int userId, tweetId;
			cin >> userId >> tweetId;
			twitter.postTweet(userId, tweetId);
			results.push_back("null");

			cout << "postTweet " << userId << ' ' << tweetId << '\n';
			cout << "null\n";
		} else if (command == "getNewsFeed") {
			int userId;
			cin >> userId;
			vector<int> feed = twitter.getNewsFeed(userId);

			string result = "[";
			for (int i = 0; i < static_cast<int>(feed.size()); ++i) {
				if (i > 0)
					result += ", ";
				result += to_string(feed[i]);
			}
			result += "]";
			results.push_back(result);

			cout << "getNewsFeed " << userId << '\n';
			cout << result << '\n';
		} else if (command == "follow") {
			int followerId, followeeId;
			cin >> followerId >> followeeId;
			twitter.follow(followerId, followeeId);
			results.push_back("null");

			cout << "follow " << followerId << ' ' << followeeId << '\n';
			cout << "null\n";
		} else if (command == "unfollow") {
			int followerId, followeeId;
			cin >> followerId >> followeeId;
			twitter.unfollow(followerId, followeeId);
			results.push_back("null");

			cout << "unfollow " << followerId << ' ' << followeeId << '\n';
			cout << "null\n";
		}
	}

	cout << "\nFinal LeetCode Output:\n[";
	for (int operation = 0; operation < static_cast<int>(results.size()); ++operation) {
		if (operation > 0)
			cout << ", ";
		cout << results[operation];
	}
	cout << "]\n";
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}