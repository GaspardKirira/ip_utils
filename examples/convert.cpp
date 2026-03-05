#include <ip_utils/ip_utils.hpp>

#include <iostream>

int main()
{
  std::string ip = "192.168.1.10";

  auto value = ip_utils::ipv4_to_uint(ip);

  std::cout << "IPv4: " << ip << "\n";
  std::cout << "Integer: " << value << "\n";

  auto back = ip_utils::uint_to_ipv4(value);

  std::cout << "Back to string: " << back << "\n";

  return 0;
}
