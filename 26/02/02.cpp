// g++ --std=c++11 01.cpp
// ./a.out input

#include <cstdio>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <cassert>
#include <map>
#include <string>

using std::vector;
using std::int32_t;
using std::int32_t;
using std::iota;
using std::ifstream;
using std::string;
//using std::map;


int32_t compute_step(int32_t curr, int32_t next, int32_t n) {
  int32_t step_;
  
  step_ = next - curr;
  if (step_ <= 0) step_ += n;  // 0  requires a step of wps.size()

  return step_;
}

int main(int argc, char* argv[]) {
  vector<int32_t> prg;
  char dummy;
  int32_t step;
  // Create a map that will store the name and age of different people
  std::map<char, int32_t> wps = { {'r', 0},
                                 {'o', 1},
                                 {'y', 2},
                                 {'g', 3},
                                 {'b', 4},
                                 {'v', 5} }; 
  if (argc > 1) {
    // Read in the data
    ifstream fin(argv[1]);
    while (fin >> dummy) {
      prg.push_back(wps[dummy]);
    }
  } else {
    // string dummy_test="obbvb";  // 16
    // string dummy_test="roygbv"; // 11
    // string dummy_test="vbgyor"; // 30
    // string dummy_test="vvvvvv"; // 35
    // string dummy_test="rybryb";  // re -> 32
    // string dummy_test="rvvvbg";  // re -> 33
    // string dummy_test="groovyyoyo";  // re -> 55
    string dummy_test="roygbvroygbvroygbv"; // re -> 103
    
    for (int32_t i=0; i<dummy_test.size(); i++) {
      dummy=dummy_test[i];
      prg.push_back(wps[dummy]);
      printf("%c %i\n", dummy, prg[i]);
    }
  }

  int32_t cur=0, tot=0;
  for (int32_t i=0; i<prg.size(); i++) {
    tot += compute_step(cur, prg[i], wps.size());
    cur = prg[i];
  }

  printf("Total distance travelled is %d.\n", tot);

  // Count the number of each letter in the programme
  vector<int32_t> let(wps.size(), 0);
  
  for (int32_t i=0; i<prg.size(); i++) {
    let[prg[i]] += 1;
  }
  
  // Now rearrange to maximise distance
  int32_t cur_re=0, tot_re=0, let_j=0, max_step=0;
  for (int32_t i=0; i<prg.size(); i++) {
    max_step = 0;
    for (int32_t j=0; j<let.size(); j++) {
      if (let[j] > 0) {
        step = compute_step(cur_re, j, wps.size());
        if (step > max_step) {
          max_step = step;
          let_j = j;
        }
      }
    }
    tot_re += max_step;
    cur_re = let_j;
    let[let_j] -= 1;
  }

  printf("\nMaximum total distance travelled is %d.\n", tot_re);

  return 0;
}
