//Maqsad Nahi Bhoolna
#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
template <typename T>
using min_heap = priority_queue<T, vector<T>, greater<T>>;
template <typename T>
using max_heap = priority_queue<T>;
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
//find_by_order(k): returns iterator to k-th smallest element (0-based)
//order_of_key(x): returns number of elements strictly less than x
#define ll long long int
#define ld long double
#define nl cout<<"\n"
#define re return 0
#define fs first
#define sc second
#define MOD 1000000007

#define vl vector<ll>
#define vll vector<vector<ll>>
#define vpii vector<pair<ll,ll>>
#define vvpii vector<vector<pair<ll,ll>>>
#define vb vector<bool>
#define vbb vector<vector<bool>>
#define vc vector<char>
#define vcc vector<vector<char>>
#define vs vector<string>
#define vss vector<vector<string>>

#define all(vec) vec.begin(), vec.end()
#define allr(vec) vec.rbegin(), vec.rend()
#define sahi(vec) sort(vec.begin(),vec.end())
#define ulta(vec) sort(vec.rbegin(),vec.rend())

#define fori(a,b) for(ll i=a;i<b;i++)
#define forj(a,b) for(ll j=a;j<b;j++)
#define fork(a,b) for(ll k=a;k<b;k++)
#define forr(a,b) for(ll r=a;r>=b;r--)

#define yes(expr) (expr)? cout<<"yes" : cout<<"no"
#define Yes(expr) (expr)? cout<<"Yes" : cout<<"No"
#define YES(expr) (expr)? cout<<"YES" : cout<<"NO"
#define print(vec) for(auto x : vec) cout<<x<<" "

#define io ios_base::sync_with_stdio(false);cin.tie(nullptr)

template <typename A, typename B>
istream& operator>>(istream &in, pair<A,B> &p) {
    in >> p.first >> p.second;
    return in;
}
template <typename T>
istream& operator>>(istream &in, vector<T> &v) {
    for (auto &x : v) in >> x;
    return in;
}

template <typename A, typename B>
ostream& operator<<(ostream &out, const pair<A,B> &p) {
    out << p.first << " " << p.second;
    return out;
}
template <typename T>
ostream& operator<<(ostream &out, const vector<T> &v) {
    for (auto &x : v) out << x << " ";
    return out;
}

class Node {
public:
    int left = 0, right = 0;      // Range boundaries [left, right]
    int value = 0, count = 0;      // Majority element value and its net count
};

using pii = pair<int, int>;

class SegmentTree {
public:
    SegmentTree(vector<int>& nums) {
        this->nums = nums;
        int n = nums.size();
        nodes.resize(n << 2);  // Allocate 4n nodes for the segment tree
        for (int i = 0; i < nodes.size(); ++i) {
            nodes[i] = new Node();
        }
        build(1, 1, n);  // Build tree with 1-based indexing
    }

    // Query the majority element in range [l, r]
    // Returns {majority_value, net_count} using Moore's Voting Algorithm
    pii query(int nodeIdx, int queryLeft, int queryRight) {
        // If current node's range is completely within query range
        if (nodes[nodeIdx]->left >= queryLeft && nodes[nodeIdx]->right <= queryRight) {
            return {nodes[nodeIdx]->value, nodes[nodeIdx]->count};
        }

        int mid = (nodes[nodeIdx]->left + nodes[nodeIdx]->right) >> 1;

        // Query is entirely in left subtree
        if (queryRight <= mid) {
            return query(nodeIdx << 1, queryLeft, queryRight);
        }

        // Query is entirely in right subtree
        if (queryLeft > mid) {
            return query(nodeIdx << 1 | 1, queryLeft, queryRight);
        }

        // Query spans both subtrees - merge results using Moore's algorithm
        auto leftResult = query(nodeIdx << 1, queryLeft, queryRight);
        auto rightResult = query(nodeIdx << 1 | 1, queryLeft, queryRight);

        // Merge two segments' majority elements
        if (leftResult.first == rightResult.first) {
            // Same majority element - add counts
            leftResult.second += rightResult.second;
        } else if (leftResult.second >= rightResult.second) {
            // Left majority survives - subtract right count
            leftResult.second -= rightResult.second;
        } else {
            // Right majority survives - subtract left count
            rightResult.second -= leftResult.second;
            leftResult = rightResult;
        }
        return leftResult;
    }

private:
    vector<Node*> nodes;  // Segment tree nodes
    vector<int> nums;     // Original array

    // Build segment tree recursively
    void build(int nodeIdx, int rangeLeft, int rangeRight) {
        nodes[nodeIdx]->left = rangeLeft;
        nodes[nodeIdx]->right = rangeRight;

        // Leaf node - single element
        if (rangeLeft == rangeRight) {
            nodes[nodeIdx]->value = nums[rangeLeft - 1];  // Convert to 0-based index
            nodes[nodeIdx]->count = 1;
            return;
        }

        // Build left and right subtrees
        int mid = (rangeLeft + rangeRight) >> 1;
        build(nodeIdx << 1, rangeLeft, mid);
        build(nodeIdx << 1 | 1, mid + 1, rangeRight);

        // Update current node based on children
        pushUp(nodeIdx);
    }

    // Update parent node based on its children using Moore's Voting Algorithm
    void pushUp(int nodeIdx) {
        int leftChild = nodeIdx << 1;
        int rightChild = nodeIdx << 1 | 1;

        if (nodes[leftChild]->value == nodes[rightChild]->value) {
            // Same majority element in both children
            nodes[nodeIdx]->value = nodes[leftChild]->value;
            nodes[nodeIdx]->count = nodes[leftChild]->count + nodes[rightChild]->count;
        } else if (nodes[leftChild]->count >= nodes[rightChild]->count) {
            // Left child's majority element survives
            nodes[nodeIdx]->value = nodes[leftChild]->value;
            nodes[nodeIdx]->count = nodes[leftChild]->count - nodes[rightChild]->count;
        } else {
            // Right child's majority element survives
            nodes[nodeIdx]->value = nodes[rightChild]->value;
            nodes[nodeIdx]->count = nodes[rightChild]->count - nodes[leftChild]->count;
        }
    }
};

class MajorityChecker {
public:
    MajorityChecker(vector<int>& arr) {
        segmentTree = new SegmentTree(arr);

        // Build position map for each unique value
        for (int i = 0; i < arr.size(); ++i) {
            valuePositions[arr[i]].push_back(i);
        }
    }

    // Query if there's a majority element in range [left, right] with frequency >= threshold
    int query(int left, int right, int threshold) {
        // Get potential majority element using segment tree
        int candidateValue = segmentTree->query(1, left + 1, right + 1).first;

        // Verify if candidate appears >= threshold times in the range
        auto leftIter = lower_bound(valuePositions[candidateValue].begin(),
                                   valuePositions[candidateValue].end(), left);
        auto rightIter = lower_bound(valuePositions[candidateValue].begin(),
                                    valuePositions[candidateValue].end(), right + 1);

        // Count occurrences in range
        int occurrences = rightIter - leftIter;
        return occurrences >= threshold ? candidateValue : 0;
    }

private:
    unordered_map<int, vector<int>> valuePositions;  // Map from value to its positions
    SegmentTree* segmentTree;                        // Segment tree for range majority queries
};

int main()
{
    io;
    ll t = 1;
    // cin>>t;
    while(t--)
    {
        ll n,q;
        cin>>n>>q;
        vector<int> a(n);
        cin>>a;
        MajorityChecker st(a);
        fori(0,q)
        {
            ll u,v;
            cin>>u>>v;
            u--;v--;
            ll ans = st.query(u,v,((v-u+1)+2)/2);
            cout<<ans;
            nl;
        }
    }
    return 0;
}