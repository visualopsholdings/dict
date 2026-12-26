#include <tuple>
#include <iostream>
#include <string>

using namespace std;

template<typename... Args>
class LispTuple {
  private:
    tuple<Args...> data;
    
  public:
    LispTuple(Args... args) : data(args...) {}
    
    // Equivalent to car
    auto car() const {
      return get<0>(data);
    }
    
    // Create new tuple without first element (cdr equivalent)
    template<size_t... I>
    auto cdr_impl(index_sequence<I...>) const {
      // For a tuple with 3 elements (indices 0,1,2), make_index_sequence<2> generates 0,1
      // We want to return elements at indices 1,2, so we transform index I to I+1
      return tuple<tuple_element_t<I+1, tuple<Args...>>...>(
        get<I+1>(data)...);
    }
    
    // Helper to generate the right index sequence - fixed version
    auto cdr() const {
      // For a 3-element tuple, we want to generate indices 1,2 (not 0,1)
      // We use make_index_sequence<sizeof...(Args)-1> to get 0,1 for 3 elements
      // But we need to get elements 1,2, so we transform indices
      constexpr size_t tuple_size = sizeof...(Args);
      if constexpr (tuple_size > 1) {
        // This creates a sequence 0,1,...,tuple_size-2 and we'll get elements 1,2,...,tuple_size-1
        return cdr_impl(make_index_sequence<tuple_size - 1>{});
      } else {
        // Return empty tuple for edge case
        return tuple<>{};
      }
    }
};

int main() {
  LispTuple<int, string, double, int> t{42, "hello", 3.14, 4};
  
  // Use it like Lisp
  auto first = t.car();
  auto rest = t.cdr();

  cout << first << endl;
  cout << get<0>(rest) << endl;
  cout << get<1>(rest) << endl;
  cout << get<2>(rest) << endl;
  
  return 0;
}