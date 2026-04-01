
#include <cstdio>

struct Treap {
    int *key, *prio, *lc, *rc;
    int root, tot, cap;
    unsigned int seed;

    Treap(): key(0), prio(0), lc(0), rc(0), root(0), tot(0), cap(0), seed(2463534242u) {}

    inline unsigned int rng() {
        unsigned int x = seed;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        seed = x;
        return x;
    }

    void init(int ncap) {
        cap = ncap + 5;
        key = new int[cap];
        prio = new int[cap];
        lc = new int[cap];
        rc = new int[cap];
        root = 0; tot = 0;
        key[0]=prio[0]=lc[0]=rc[0]=0;
    }

    int newnode(int x){
        ++tot;
        key[tot] = x;
        prio[tot] = (int)(rng() & 0x7fffffff);
        lc[tot] = rc[tot] = 0;
        return tot;
    }

    inline void rotL(int &p){ int q = rc[p]; rc[p] = lc[q]; lc[q] = p; p = q; }
    inline void rotR(int &p){ int q = lc[p]; lc[p] = rc[q]; rc[q] = p; p = q; }

    void insert(int &p, int x){
        if(!p){ p = newnode(x); return; }
        if(x < key[p]){ insert(lc[p], x); if(prio[lc[p]] > prio[p]) rotR(p); }
        else if(x > key[p]){ insert(rc[p], x); if(prio[rc[p]] > prio[p]) rotL(p); }
        else { /* duplicate, ignore */ }
    }

    void erase(int &p, int x){
        if(!p) return;
        if(x < key[p]) erase(lc[p], x);
        else if(x > key[p]) erase(rc[p], x);
        else{
            if(!lc[p] && !rc[p]){ p = 0; }
            else if(!lc[p]){ p = rc[p]; }
            else if(!rc[p]){ p = lc[p]; }
            else{
                if(prio[lc[p]] > prio[rc[p]]){ rotR(p); erase(rc[p], x); }
                else{ rotL(p); erase(lc[p], x); }
            }
        }
    }

    int predecessor(int x, int &res){
        int p = root;
        int found = 0;
        while(p){
            if(key[p] < x){ res = key[p]; found = 1; p = rc[p]; }
            else p = lc[p];
        }
        return found;
    }

    int successor(int x, int &res){
        int p = root;
        int found = 0;
        while(p){
            if(key[p] > x){ res = key[p]; found = 1; p = lc[p]; }
            else p = rc[p];
        }
        return found;
    }

    inline void insert(int x){ insert(root, x); }
    inline void erase(int x){ erase(root, x); }
    inline int empty() const { return root == 0; }
};

static inline int str_eq(const char *a, const char *b){
    while(*a && *b && *a == *b){ ++a; ++b; }
    return (*a==0 && *b==0);
}

int main(){
    int n;
    if (std::scanf("%d", &n) != 1) return 0;
    Treap t;
    t.init(n);
    int pos = 0;
    int dir = 1; // 1 up, -1 down
    char cmd[16];
    for(int i=0;i<n;i++){
        if (std::scanf("%15s", cmd) != 1) return 0;
        if (str_eq(cmd, "add")) {
            int x; std::scanf("%d", &x);
            t.insert(x);
        } else if (str_eq(cmd, "cancel")) {
            int x; std::scanf("%d", &x);
            t.erase(x);
        } else if (str_eq(cmd, "action")) {
            if (t.empty()) {
                // do nothing
            } else if (dir == 1) {
                int nxt;
                if (t.successor(pos, nxt)) {
                    pos = nxt;
                    t.erase(pos);
                } else {
                    dir = -1;
                    int prv;
                    if (t.predecessor(pos, prv)) {
                        pos = prv;
                        t.erase(pos);
                    }
                }
            } else { // dir == -1
                int prv;
                if (t.predecessor(pos, prv)) {
                    pos = prv;
                    t.erase(pos);
                } else {
                    dir = 1;
                    int nxt;
                    if (t.successor(pos, nxt)) {
                        pos = nxt;
                        t.erase(pos);
                    }
                }
            }
        } else if (str_eq(cmd, "locate")) {
            std::printf("%d\n", pos);
        }
    }
    return 0;
}
