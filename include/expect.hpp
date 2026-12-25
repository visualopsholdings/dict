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
    
  template<size_t N>
  constexpr auto make_empty_tuple() const {
    if constexpr (N == 1) {
      return std::make_tuple(false, std::string{});
    }
    else if constexpr (N == 2) {
      return std::make_tuple(false, std::string{}, std::string{});
    }
    else if constexpr (N == 3) {
      return std::make_tuple(false, std::string{}, std::string{}, std::string{});
    } 
    else if constexpr (N == 4) {
      return std::make_tuple(false, std::string{}, std::string{}, std::string{}, std::string{});
    }
    else if constexpr (N == 5) {
      return std::make_tuple(false, std::string{}, std::string{}, std::string{}, std::string{}, std::string{});
    }
    else if constexpr (N == 6) {
      return std::make_tuple(false, std::string{}, std::string{}, std::string{}, std::string{}, std::string{}, std::string{});
    }
    else if constexpr (N == 7) {
      return std::make_tuple(false, std::string{}, std::string{}, std::string{}, std::string{}, std::string{}, std::string{}, std::string{});
    }
    else if constexpr (N == 8) {
      return std::make_tuple(false, std::string{}, std::string{}, std::string{}, std::string{}, std::string{}, std::string{}, std::string{}, std::string{});
    }
  }
  
  std::tuple<bool, std::string> values(const std::string a1) const {
    auto v = Dict::getStringG(_obj, a1);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a1;
      return make_empty_tuple<1>();
    }
    return std::make_tuple(true, *v);
  }
  
  std::tuple<bool, std::string, std::string> values(const std::string a1, const std::string a2) const {
    auto [g, v1] = values(a1);
    if (!g) {
      return make_empty_tuple<2>();
    }
    auto v = Dict::getStringG(_obj, a2);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a2;
      return make_empty_tuple<2>();
    }
    return std::make_tuple(true, v1, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string> values(const std::string a1, const std::string a2, const std::string a3) const {
    auto [g, v1, v2] = values(a1, a2);
    if (!g) {
      return make_empty_tuple<3>();
    }
    auto v = Dict::getStringG(_obj, a3);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a3;
      return make_empty_tuple<3>();
    }
    return std::make_tuple(true, v1, v2, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string> values(const std::string a1, const std::string a2, const std::string a3, const std::string a4) const {
    auto [g, v1, v2, v3] = values(a1, a2, a3);
    if (!g) {
      return make_empty_tuple<4>();
    }
    auto v = Dict::getStringG(_obj, a4);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a4;
      return make_empty_tuple<4>();
    }
    return std::make_tuple(true, v1, v2, v3, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string, std::string> values(const std::string a1, const std::string a2, const std::string a3, const std::string a4, const std::string a5) const {
    auto [g, v1, v2, v3, v4] = values(a1, a2, a3, a4);
    if (!g) {
      return make_empty_tuple<5>();
    }
    auto v = Dict::getStringG(_obj, a5);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a5;
      return make_empty_tuple<5>();
    }
    return std::make_tuple(true, v1, v2, v3, v4, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string, std::string, std::string> values(const std::string a1, const std::string a2, const std::string a3, const std::string a4, const std::string a5, const std::string a6) const {
    auto [g, v1, v2, v3, v4, v5] = values(a1, a2, a3, a4, a5);
    if (!g) {
      return make_empty_tuple<6>();
    }
    auto v = Dict::getStringG(_obj, a6);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a6;
      return make_empty_tuple<6>();
    }
    return std::make_tuple(true, v1, v2, v3, v4, v5, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string, std::string, std::string, std::string> values(const std::string a1, const std::string a2, const std::string a3, const std::string a4, const std::string a5, const std::string a6, const std::string a7) const {
    auto [g, v1, v2, v3, v4, v5, v6] = values(a1, a2, a3, a4, a5, a6);
    if (!g) {
      return make_empty_tuple<7>();
    }
    auto v = Dict::getStringG(_obj, a7);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a7;
      return make_empty_tuple<7>();
    }
    return std::make_tuple(true, v1, v2, v3, v4, v5, v6, *v);
  }
  
  std::tuple<bool, std::string, std::string, std::string, std::string, std::string, std::string, std::string, std::string> values(const std::string a1, const std::string a2, const std::string a3, const std::string a4, const std::string a5, const std::string a6, const std::string a7, const std::string a8) const {
    auto [g, v1, v2, v3, v4, v5, v6, v7] = values(a1, a2, a3, a4, a5, a6, a7);
    if (!g) {
      return make_empty_tuple<8>();
    }
    auto v = Dict::getStringG(_obj, a8);
    if (!v) {
      BOOST_LOG_TRIVIAL(error) << "missing " << a8;
      return make_empty_tuple<8>();
    }
    return std::make_tuple(true, v1, v2, v3, v4, v5, v6, v7, *v);
  }
  
private:
  const DictG& _obj;
   
};

};

#endif // H_expect
