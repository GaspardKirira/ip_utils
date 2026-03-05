#include <ip_utils/ip_utils.hpp>

#include <iostream>

int main()
{
  std::string ip = "192.168.1.5";

  if (ip_utils::is_private_ipv4(ip))
    std::cout << ip << " is private\n";
  else
    std::cout << ip << " is public\n";

  return 0;
}
