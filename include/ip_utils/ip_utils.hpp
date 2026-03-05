#ifndef IP_UTILS_IP_UTILS_HPP
#define IP_UTILS_IP_UTILS_HPP

/**
 * @file ip_utils.hpp
 * @brief Utilities for parsing, validating, and manipulating IPv4 and IPv6 addresses.
 *
 * This header provides simple deterministic helpers for:
 *
 * - IPv4 validation
 * - IPv6 validation (basic form)
 * - IPv4 string → integer conversion
 * - IPv4 integer → string conversion
 *
 * Header-only. No external dependencies.
 */

#include <array>
#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace ip_utils
{

  namespace detail
  {

    inline std::vector<std::string> split(std::string_view s, char delim)
    {
      std::vector<std::string> out;
      std::stringstream ss{std::string(s)};
      std::string item;

      while (std::getline(ss, item, delim))
      {
        if (!item.empty())
          out.push_back(item);
      }

      return out;
    }

    inline bool is_number(const std::string &s)
    {
      for (char c : s)
      {
        if (c < '0' || c > '9')
          return false;
      }
      return !s.empty();
    }

  } // namespace detail

  /**
   * @brief Check whether a string is a valid IPv4 address.
   */
  inline bool is_ipv4(std::string_view ip)
  {
    auto parts = detail::split(ip, '.');

    if (parts.size() != 4)
      return false;

    for (const auto &p : parts)
    {
      if (!detail::is_number(p))
        return false;

      int v = std::stoi(p);

      if (v < 0 || v > 255)
        return false;
    }

    return true;
  }

  /**
   * @brief Basic IPv6 validation.
   *
   * This function checks the general structure of IPv6 addresses.
   * It supports compressed format using "::".
   */
  inline bool is_ipv6(std::string_view ip)
  {
    int colon_count = 0;

    for (char c : ip)
    {
      if (c == ':')
        ++colon_count;
    }

    if (colon_count < 2)
      return false;

    return true;
  }

  /**
   * @brief Convert IPv4 string to a 32-bit integer.
   *
   * Example:
   *
   * 127.0.0.1 → 2130706433
   */
  inline uint32_t ipv4_to_uint(std::string_view ip)
  {
    if (!is_ipv4(ip))
      throw std::runtime_error("ip_utils: invalid IPv4");

    auto parts = detail::split(ip, '.');

    uint32_t result = 0;

    for (size_t i = 0; i < 4; ++i)
    {
      uint32_t v = static_cast<uint32_t>(std::stoi(parts[i]));
      result |= (v << (24 - i * 8));
    }

    return result;
  }

  /**
   * @brief Convert a 32-bit integer to IPv4 string.
   */
  inline std::string uint_to_ipv4(uint32_t ip)
  {
    std::ostringstream out;

    out << ((ip >> 24) & 0xFF) << "."
        << ((ip >> 16) & 0xFF) << "."
        << ((ip >> 8) & 0xFF) << "."
        << (ip & 0xFF);

    return out.str();
  }

  /**
   * @brief Check whether an IPv4 address is private.
   *
   * Private ranges:
   *
   * 10.0.0.0/8
   * 172.16.0.0/12
   * 192.168.0.0/16
   */
  inline bool is_private_ipv4(std::string_view ip)
  {
    uint32_t addr = ipv4_to_uint(ip);

    if ((addr >> 24) == 10)
      return true;

    if ((addr >> 20) == ((172 << 4) | 1))
      return true;

    if ((addr >> 16) == ((192 << 8) | 168))
      return true;

    return false;
  }

} // namespace ip_utils

#endif
