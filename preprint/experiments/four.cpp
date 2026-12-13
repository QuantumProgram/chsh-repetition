// Exact decision procedure for four simultaneous CHSH games.
// Compile as C++17. All counters except the node totals fit into signed int.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
using Row = std::array<int,16>;
using Table = std::array<Row,16>;
using Mask = unsigned;

int size(Mask s) {
    int k = 0;
    while (s) { ++k; s &= s-1; }
    return k;
}

// Images of a set of 4-bit strings by translations and permutations of wires.
std::array<bool,65536> seen{};
void mark_images(Mask s) {
    std::array<int,4> p = {0,1,2,3};
    do {
        for (int shift=0; shift<16; ++shift) {
            Mask image=0;
            for (int x=0; x<16; ++x) if (s & (1u<<x)) {
                int z=shift;
                for (int i=0; i<4; ++i) z ^= ((x>>i)&1)<<p[i];
                image |= 1u<<z;
            }
            seen[image]=true;
        }
    } while (std::next_permutation(p.begin(),p.end()));
}

struct Decision {
    int target, bound;
    bool plain=false;
    Table count{};
    Row alice{};
    std::uint64_t nodes=0;

    void update(int x, int a, int change) {
        alice[x]=a;
        for (int y=0; y<16; ++y) count[y][a^(x&y)] += change;
    }

    bool search(Mask remaining) {
        ++nodes;
        const int r=size(remaining);
        Row peak{};
        int base=0;
        for (int y=0; y<16; ++y) {
            peak[y]=*std::max_element(count[y].begin(),count[y].end());
            if (!plain && peak[y]>bound) return false;
            base+=peak[y];
        }
        if (base+r*bound<target) return false;
        if (!r) return true;
        // For each unfinished row, try every nonzero answer.
        // Its maximum certified contribution is at most r*bound.
        int total=0, next=-1;
        Row best{};
        Table gain{};
        for (int x=0; x<16; ++x) if (remaining & (1u<<x)) {
            for (int a=1; a<16; ++a) {
                int g=0;
                for (int y=0; y<16; ++y) if (plain ? y!=0 : peak[y]<bound) {
                    const int deficit=peak[y]-count[y][a^(x&y)];
                    g+=std::max(0,r-deficit);
                }
                gain[x][a]=std::min(g,r*bound);
                best[x]=std::max(best[x],gain[x][a]);
            }
            total+=best[x];
            if (next<0 || best[x]<best[next]) next=x;
        }
        int need=r*(target-base);
        if (total<need) return false;
        for (int a=1; a<16; ++a) {
            if (total-best[next]+gain[next][a]<need) continue;
            update(next,a,1);
            if (search(remaining ^ (1u<<next))) return true;
            update(next,a,-1);
        }
        return false;
    }

    bool decide(Mask zeros) {
        for (int x=0; x<16; ++x) if (zeros & (1u<<x)) update(x,0,1);
        return search(65535u ^ zeros);
    }
};

int main(int argc, char **argv) {
    const bool all = argc==2 && std::string(argv[1])=="--all";
    const bool plain = argc==2 && std::string(argv[1])=="--plain";
    if (argc>1 && !all && !plain) throw std::runtime_error("use --all, --plain or no arguments");
    std::array<std::uint64_t,17> calls{};
    std::array<int,17> orbits{};
    // If the maximum is at least 101, one vertex has degree at least 7.
    std::vector<Mask> jobs;
    for (Mask s=1; s<=65535u; ++s) {
        const int d=size(s);
        if (d<7 || seen[s]) continue;
        if (!all) mark_images(s);
        ++orbits[d];
        jobs.push_back(s);
    }
    std::vector<std::uint64_t> costs(jobs.size());
#ifdef _OPENMP
    #pragma omp parallel for schedule(dynamic,4)
#endif
    for (int i=0; i<(int)jobs.size(); ++i) {
        Decision instance{101,plain ? 16 : size(jobs[i]),plain};
        if (instance.decide(jobs[i])) throw std::runtime_error("unexpected 101 witness");
        costs[i]=instance.nodes;
    }
    for (int i=0; i<(int)jobs.size(); ++i) calls[size(jobs[i])] += costs[i];
    std::cout<<"degree  sets  search nodes\n";
    for (int d=7; d<=16; ++d)
        std::cout<<d<<"  "<<orbits[d]<<"  "<<calls[d]<<"\n";
    std::cout<<"Total  "<<std::accumulate(orbits.begin(),orbits.end(),0)<<"  "
             <<std::accumulate(calls.begin(),calls.end(),std::uint64_t(0))<<"\n";
    // Independent direct check of a product of two two-copy strategies.
    int score=0;
    for (int x=0;x<16;++x) for (int y=0;y<16;++y) {
        int a=x & (x>>1) & 5;
        int b=y & (y<<1) & 10;
        score+=(a^b)==(x&y);
    }
    if (score!=100) throw std::runtime_error("lower witness failed");
    // Positive control: rerun the actual decision routine at 100.
    Mask zeros=0;
    for (int x=0;x<16;++x) if (!(x & (x>>1) & 5)) zeros|=1u<<x;
    Decision control{100,size(zeros)};
    if (!control.decide(zeros)) throw std::runtime_error("positive control failed");
    std::cout<<"No optimum >=101. Direct witness and decision control both give 100.\n";
}
