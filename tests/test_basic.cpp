#include <ip_utils/ip_utils.hpp>

#include <cassert>
#include <iostream>

void test_is_ipv4()
{
  assert(ip_utils::is_ipv4("0.0.0.0"));
  assert(ip_utils::is_ipv4("127.0.0.1"));
  assert(ip_utils::is_ipv4("192.168.1.10"));
  assert(ip_utils::is_ipv4("255.255.255.255"));

  assert(!ip_utils::is_ipv4(""));
  assert(!ip_utils::is_ipv4("1.2.3"));
  assert(!ip_utils::is_ipv4("1.2.3.4.5"));
  assert(!ip_utils::is_ipv4("1.2.3.-1"));
  assert(!ip_utils::is_ipv4("1.2.3.256"));
  assert(!ip_utils::is_ipv4("1.2.3.a"));
  assert(!ip_utils::is_ipv4("1.2..3"));
  assert(!ip_utils::is_ipv4(".1.2.3"));
  assert(!ip_utils::is_ipv4("1.2.3."));
}

void test_is_ipv6_basic()
{
  // Basic acceptance (structure-only)
  assert(ip_utils::is_ipv6("::1"));
  assert(ip_utils::is_ipv6("2001:db8::1"));
  assert(ip_utils::is_ipv6("fe80::1234:5678:9abc:def0"));

  assert(!ip_utils::is_ipv6("127.0.0.1"));
  assert(!ip_utils::is_ipv6("abc"));
  assert(!ip_utils::is_ipv6(""));
}

void test_ipv4_to_uint_and_back()
{
  const auto v = ip_utils::ipv4_to_uint("127.0.0.1");
  const auto s = ip_utils::uint_to_ipv4(v);

  assert(s == "127.0.0.1");
}

void test_is_private_ipv4()
{
  assert(ip_utils::is_private_ipv4("10.0.0.1"));
  assert(ip_utils::is_private_ipv4("10.255.255.255"));

  assert(ip_utils::is_private_ipv4("172.16.0.1"));
  assert(ip_utils::is_private_ipv4("172.31.255.255"));

  assert(ip_utils::is_private_ipv4("192.168.0.1"));
  assert(ip_utils::is_private_ipv4("192.168.255.255"));

  assert(!ip_utils::is_private_ipv4("8.8.8.8"));
  assert(!ip_utils::is_private_ipv4("1.1.1.1"));
  assert(!ip_utils::is_private_ipv4("100.64.0.1"));
}

int main()
{
  test_is_ipv4();
  test_is_ipv6_basic();
  test_ipv4_to_uint_and_back();
  test_is_private_ipv4();

  std::cout << "ip_utils tests passed\n";
  return 0;
}
