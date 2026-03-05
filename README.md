# ip_utils

Utilities for parsing, validating, and manipulating IPv4 and IPv6 addresses.

`ip_utils` provides simple deterministic helpers for working with IP addresses in modern C++.

Header-only. Zero external dependencies.

## Download

https://vixcpp.com/registry/pkg/gaspardkirira/ip_utils

## Why ip_utils?

IP address handling appears everywhere in backend systems:

- HTTP servers
- Reverse proxies
- API gateways
- Rate limiting systems
- Firewall rules
- Network monitoring
- Log analysis
- Security systems

Many applications need to:

- validate incoming IP addresses
- convert IPv4 addresses to numeric form
- detect private network addresses
- process network logs

This library provides minimal utilities for these common operations.

No external networking libraries.

No platform-specific APIs.

Just deterministic helpers for IP processing.

## Features

- IPv4 validation
- Basic IPv6 validation
- IPv4 string → integer conversion
- IPv4 integer → string conversion
- Private IPv4 detection
- Deterministic behavior
- Header-only simplicity

No external dependencies.

No runtime allocations beyond standard containers.

## Installation

### Using Vix Registry

```bash
vix add gaspardkirira/ip_utils
vix deps
```

### Manual

```bash
git clone https://github.com/GaspardKirira/ip_utils.git
```

Add the `include/` directory to your project.

## Dependency

Requires C++17 or newer. No external dependencies.

## Quick examples

### Validate IPv4

```cpp
#include <ip_utils/ip_utils.hpp>
#include <iostream>

int main()
{
    std::string ip = "127.0.0.1";

    if (ip_utils::is_ipv4(ip))
        std::cout << "valid IPv4\n";
}
```

### Convert IPv4 to integer

```cpp
#include <ip_utils/ip_utils.hpp>
#include <iostream>

int main()
{
    auto value = ip_utils::ipv4_to_uint("192.168.1.10");

    std::cout << value << std::endl;
}
```

### Convert integer back to IPv4

```cpp
#include <ip_utils/ip_utils.hpp>
#include <iostream>

int main()
{
    uint32_t ip = 3232235786;

    std::cout << ip_utils::uint_to_ipv4(ip) << std::endl;
}
```

### Detect private networks

```cpp
#include <ip_utils/ip_utils.hpp>
#include <iostream>

int main()
{
    std::string ip = "192.168.1.5";

    if (ip_utils::is_private_ipv4(ip))
        std::cout << "private network\n";
}
```

## API overview

Core functions:

- `ip_utils::is_ipv4(ip)`
- `ip_utils::is_ipv6(ip)`
- `ip_utils::ipv4_to_uint(ip)`
- `ip_utils::uint_to_ipv4(value)`
- `ip_utils::is_private_ipv4(ip)`

## Semantics

IPv4 range:

`0.0.0.0` → `255.255.255.255`

Private IPv4 ranges:

| Range | CIDR |
|------|------|
| 10.0.0.0 → 10.255.255.255 | 10.0.0.0/8 |
| 172.16.0.0 → 172.31.255.255 | 172.16.0.0/12 |
| 192.168.0.0 → 192.168.255.255 | 192.168.0.0/16 |

These ranges are commonly used for internal networks.

## Complexity

| Operation | Time complexity |
|----------|-----------------|
| IPv4 validation | O(n) |
| IPv6 validation | O(n) |
| IPv4 conversion | O(1) |

Where `n` is the input string length.

## Design principles

- Deterministic behavior
- Minimal implementation
- No platform dependencies
- Header-only simplicity
- Predictable performance

This library provides IP address utilities only.

If you need:

- CIDR range matching
- subnet calculations
- firewall rule engines
- DNS resolution
- network sockets

Build them on top of this layer.

## Tests

Run:

```bash
vix build
vix test
```

Tests verify:

- IPv4 validation
- IPv6 detection
- IPv4 numeric conversion
- private address detection
- invalid input handling

## License

MIT License\
Copyright (c) Gaspard Kirira

