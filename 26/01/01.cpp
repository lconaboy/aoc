// g++ --std=c++11 01.cpp
// ./a.out input

#include <cstdio>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <cassert>

using std::vector;
using std::int32_t;
using std::iota;
using std::ifstream;

#define NPROD 3

int main(int argc, char* argv[]) {
  // vector<int32_t> ids = {57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 43,
  //                        76, 43, 78, 57, 45, 57, 76, 43, 43, 76};
  vector<int32_t> ids;
  vector<int32_t> unq_ids;
  int32_t dummy;

  assert(argc > 1);

  // Read in the data
  ifstream fin(argv[1]);
  while (fin >> dummy) {
    ids.push_back(dummy);
  }

  // Find unique elements
  for (int32_t i=0; i<ids.size(); i++) {
    bool is_unq=true;

    for (int32_t j=0; j<unq_ids.size(); j++) {
      is_unq = is_unq && (ids[i] != unq_ids[j]);
    }

    if (is_unq) {
      // unq_ids[nunq] = ids[i];
      // nunq++;
      unq_ids.push_back(ids[i]);
    }
  }

  // Count the appearance of each unique ID
  vector<int32_t> cnt_unq_ids(unq_ids.size());
  
  for (int32_t i=0; i<unq_ids.size(); i++) {
    for (int32_t j=0; j<ids.size(); j++) {
      cnt_unq_ids[i] += (unq_ids[i] == ids[j]);
    }
  }

  // Sort by number of appearances
  // https://stackoverflow.com/a/12399290
  vector <int32_t> idx_unq_ids(cnt_unq_ids.size());;
  iota(idx_unq_ids.begin(), idx_unq_ids.end(), 0);  // e.g. arange
  stable_sort(idx_unq_ids.begin(), idx_unq_ids.end(),
              [&](int32_t i, int32_t j) 
              {return cnt_unq_ids[i] > cnt_unq_ids[j];});

  // for (int32_t i=0; i<unq_ids.size(); i++) {
  //   printf("%d %d\n", unq_ids[idx_unq_ids[i]], cnt_unq_ids[idx_unq_ids[i]]);
  // }

  int32_t prod_most=1, prod_least=1;
  for (int32_t i=0; i<NPROD; i++) {
    prod_most *= unq_ids[idx_unq_ids[i]];
    prod_least *= unq_ids[idx_unq_ids[idx_unq_ids.size()-i-1]];
  }

  printf("The %d indices appearing most often in %s multiply to make %d, while the %d appearing least often multiply to %d.\n", NPROD, argv[1], prod_most, NPROD, prod_least);

  return 0;
}
