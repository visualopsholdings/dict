/*
  expect.hpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 29-Mar-2026
    
  Consise argument parsing.

  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/dict
*/

#ifndef H_expect
#define H_expect

#include "dict.hpp"

#include <tuple>
#include <string>
#include <boost/log/trivial.hpp>

namespace vops {

class Expect {
  
public:
  Expect(const DictG &obj): _obj(obj) {};
    
  // Qwen3 Coder helped with this complex code.
  template<size_t Count>
  struct make_empty_tuple {
    template<size_t... Is>
    static constexpr auto generate_impl(std::index_sequence<Is...>) {
      // Use a helper to ensure valid expansion
      return std::make_tuple(false, ((void)Is, std::string{})...);
    }
    
    static constexpr auto generate() {
      return generate_impl(std::make_index_sequence<Count>{});
    }
  };
  
  std::tuple<bool, std::string> values(const std::string &a1) const {
    auto v = Dict::getStringG(_obj, a1);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a1;
      return make_empty_tuple<1>::generate();
    }
    return std::make_tuple(true, *v);
  }
  
  std::tuple<bool, std::string, std::string> values(const std::string &a1, const std::string &a2) const {
    auto [g, v1] = values(a1);
    if (!g) {
      return make_empty_tuple<2>::generate();
    }
    auto v = Dict::getStringG(_obj, a2);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a2;
      return make_empty_tuple<2>::generate();
    }
    return std::make_tuple(true, v1, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string> values(const std::string &a1, const std::string &a2, const std::string &a3) const {
    auto [g, v1, v2] = values(a1, a2);
    if (!g) {
      return make_empty_tuple<3>::generate();
    }
    auto v = Dict::getStringG(_obj, a3);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a3;
      return make_empty_tuple<3>::generate();
    }
    return std::make_tuple(true, v1, v2, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string> values(const std::string &a1, const std::string &a2, const std::string &a3, const std::string &a4) const {
    auto [g, v1, v2, v3] = values(a1, a2, a3);
    if (!g) {
      return make_empty_tuple<4>::generate();
    }
    auto v = Dict::getStringG(_obj, a4);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a4;
      return make_empty_tuple<4>::generate();
    }
    return std::make_tuple(true, v1, v2, v3, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string, std::string> values(const std::string &a1, const std::string &a2, const std::string &a3, const std::string &a4, const std::string &a5) const {
    auto [g, v1, v2, v3, v4] = values(a1, a2, a3, a4);
    if (!g) {
      return make_empty_tuple<5>::generate();
    }
    auto v = Dict::getStringG(_obj, a5);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a5;
      return make_empty_tuple<5>::generate();
    }
    return std::make_tuple(true, v1, v2, v3, v4, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string, std::string, std::string> values(const std::string &a1, const std::string &a2, const std::string &a3, const std::string &a4, const std::string &a5, const std::string &a6) const {
    auto [g, v1, v2, v3, v4, v5] = values(a1, a2, a3, a4, a5);
    if (!g) {
      return make_empty_tuple<6>::generate();
    }
    auto v = Dict::getStringG(_obj, a6);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a6;
      return make_empty_tuple<6>::generate();
    }
    return std::make_tuple(true, v1, v2, v3, v4, v5, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string, std::string, std::string, std::string> values(const std::string &a1, const std::string &a2, const std::string &a3, const std::string &a4, const std::string &a5, const std::string &a6, const std::string &a7) const {
    auto [g, v1, v2, v3, v4, v5, v6] = values(a1, a2, a3, a4, a5, a6);
    if (!g) {
      return make_empty_tuple<7>::generate();
    }
    auto v = Dict::getStringG(_obj, a7);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a7;
      return make_empty_tuple<7>::generate();
    }
    return std::make_tuple(true, v1, v2, v3, v4, v5, v6, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string, std::string, std::string, std::string, std::string> values(const std::string &a1, const std::string &a2, const std::string &a3, const std::string &a4, const std::string &a5, const std::string &a6, const std::string &a7, const std::string &a8) const {
    auto [g, v1, v2, v3, v4, v5, v6, v7] = values(a1, a2, a3, a4, a5, a6, a7);
    if (!g) {
      return make_empty_tuple<8>::generate();
    }
    auto v = Dict::getStringG(_obj, a8);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a8;
      return make_empty_tuple<8>::generate();
    }
    return std::make_tuple(true, v1, v2, v3, v4, v5, v6, v7, *v);
  }
  
private:
  const DictG& _obj;
   
};

};

#endif // H_expect
