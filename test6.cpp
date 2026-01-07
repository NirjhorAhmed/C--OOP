#include <iostream>
#include <string>

using namespace std;

class SocialPost {
private:
    string postID;  // Private: Post identifier
    int likes;      // Private: Number of likes (>=0)
    int shares;     // Private: Number of shares (>=0)

public:
    // Default constructor: Empty ID, 0 likes, 0 shares
    SocialPost() : postID(""), likes(0), shares(0) {}

    // Parameterized constructor: ID required, likes/shares optional (defaults to 0)
    SocialPost(const string& id, int initLikes = 0, int initShares = 0)
        : postID(id), likes(max(0, initLikes)), shares(max(0, initShares)) {}

    // Copy constructor: Copy another post's data
    SocialPost(const SocialPost& other)
        : postID(other.postID), likes(other.likes), shares(other.shares) {}

    // Destructor: Optional logging
    ~SocialPost() {
        // cout << "Destroying post: " << postID << endl;  // Uncomment if needed
    }

    // Getter for postID (const, returns copy)
    string getPostID() const {
        return postID;
    }

    // Getter for likes (const)
    int getLikes() const {
        return likes;
    }

    // Getter for shares (const)
    int getShares() const {
        return shares;
    }

    // Setter for postID (const ref input)
    void setPostID(const string& id) {
        if (id.empty()) {
            cout << "Error: Post ID cannot be empty." << endl;
            return;
        }
        postID = id;
    }

    // Setter for likes (clamps to >=0)
    void setLikes(int newLikes) {
        if (newLikes < 0) {
            cout << "Error: Likes cannot be negative." << endl;
            likes = 0;
        } else {
            likes = newLikes;
        }
    }

    // Setter for shares (clamps to >=0)
    void setShares(int newShares) {
        if (newShares < 0) {
            cout << "Error: Shares cannot be negative." << endl;
            shares = 0;
        } else {
            shares = newShares;
        }
    }

    // Overload += : Add int to likes (member, returns ref for chaining)
    SocialPost& operator+=(int amount) {
        likes += max(0, amount);  // Ignore negative amounts
        return *this;
    }

    // Overload -= : Subtract int from likes, clamp to 0 (member, returns ref)
    SocialPost& operator-=(int amount) {
        likes -= max(0, amount);  // Ignore negative amounts
        if (likes < 0) likes = 0;
        return *this;
    }

    // Overload == : Check if sum(likes + shares) equal (const ref, const function)
    bool operator==(const SocialPost& other) const {
        return (likes + shares) == (other.likes + other.shares);
    }

    // Overload > : Compare viral score (likes + 3*shares) (const ref, const)
    bool operator>(const SocialPost& other) const {
        int myScore = likes + 3 * shares;
        int otherScore = other.likes + 3 * other.shares;
        return myScore > otherScore;
    }

    // Overload < : Compare viral score (const ref, const)
    bool operator<(const SocialPost& other) const {
        int myScore = likes + 3 * shares;
        int otherScore = other.likes + 3 * other.shares;
        return myScore < otherScore;
    }
};

int main() {
    // Example usage
    SocialPost post1("PostA", 10, 5);  // ID="PostA", likes=10, shares=5
    SocialPost post2("PostB", 20, 0);  // ID="PostB", likes=20, shares=0

    post1 += 50;  // Add 50 likes to post1 → likes=60
    cout << "Post1 likes: " << post1.getLikes() << endl;  // 60

    if (post1 > post2) {
        cout << "Post1 is trending more than Post2." << endl;
    } else {
        cout << "Post2 is trending more than Post1." << endl;
    }
    // Viral score: post1 (60 + 3*5=75), post2 (20 + 0=20) → Post1 > Post2

    if (post1 == post2) {
        cout << "Posts have equal popularity." << endl;
    } else {
        cout << "Posts have different popularity." << endl;
    }
    // Sum: post1 (60+5=65), post2 (20+0=20) → Not equal

    post1 -= 100;  // Subtract 100, but clamp to 0 → likes=0
    cout << "Post1 likes after -=: " << post1.getLikes() << endl;  // 0

    return 0;
}
