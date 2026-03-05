#include <ip_utils/ip_utils.hpp>

#include <iostream>

int main()
{
  std::string ip = "127.0.0.1";

  if (ip_utils::is_ipv4(ip))
    std::cout << ip << " is a valid IPv4 address\n";
  else
    std::cout << ip << " is NOT a valid IPv4 address\n";

  return 0;
}
