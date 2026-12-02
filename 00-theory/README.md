# Network theory

https://beej.us/guide/bgnet/html/split/index.html



## 2 What is a socket?

https://beej.us/guide/bgnet/html/split/what-is-a-socket.html
https://pvigier.github.io/2019/09/08/beginner-guide-game-networking.html
https://en.wikipedia.org/wiki/OSI_model

`socket()` - to get file descriptor for network communication (on Linux)
`send()` and `recv()` - socket calls

### 2.1 Two types of internet sockets

`SOCK_STREAM` - TCP (Transmission Control Protocol), reliable communication stream
`SOCK_DGRAM`  - UDP (User Datagram Protocol), unreliable fast conectionless


### 2.2 OSI network model

| Layer           | Function |
| --------------- | -------- |
| 1. Application  | Application itself and high-level protocols (HTTP, SMTP, etc.) |
| 2. Presentation | Serialization, compression and encryption |
| 3. Session      | Continuous exchange of information |
| 4. Transport    | Network protocols (TCP, UDP, etc.) |
| 5. Network      | Addressing and routing (IP) |
| 6. Data Link    | Physical addressing (MAC) |
| 7. Physical     | Hardware transmission (Ethernet, USB, etc.) |

#### 1. Application

User does something and application takes this data.

#### 2. Presentation

##### Serialization

The process of converting raw data in a format suitable for transmission. It's better to use a byte format, than a human readable one, cause this way our packets will be much smaller, tho we would need to take care of endianness of user's PCs.

Useful libs:
- [FlatBuffers](https://github.com/google/flatbuffers) by Google
- [Cap’n Proto](https://github.com/capnproto/capnproto) by Sandstorm
- [cereal](https://github.com/USCiLab/cereal) by Shane Grant and Randolph Voorhies

#### Compression

There are a few ways to compress data:
- Bit packing. Use that many bits as you need (like for example `bool` is 8 bits (1 byte), but can contain only 1 or 0, so you can use 1 bit instead of 8).
- Quantization. Use the subset of possible values (like if your variable can be only in range 100-200, then you can subtract 100, before sending it).
- Compression algorithms.
  - [Huffman coding](https://en.wikipedia.org/wiki/Huffman_coding). If 'a' repeats 50% of the time, then lets 'a' be 0, and other letters 1. If 'b' repeats 25% of the time, then lets 'b' be 10, and so on and so on.
  - [zlib](https://en.wikipedia.org/wiki/Zlib). General-purpose compression algorithm, but might be overkill for state updates, tho cool for sending big data like long texts, assets and etc.
  - [Run-length encoding](https://en.wikipedia.org/wiki/Run-length_encoding). Count occurrences, instead of sending "green green green green" you can send smth like "green x 4".
- Delta compression. Instead of sending game state every time, send only changes between game states.

#### Encryption

You need to encrypt communication for those reasons:
- privacy/confidentiality: data can be read only by receiver
- authenticity: anyone who want to impersonate a player will have to know its key
- cheating prevention: it'll be much harder to cheat

A guy from the tutorial hypes [libsodium](https://github.com/jedisct1/libsodium).

#### 3. Session

Continuous exchange of data like between user and server.

#### 4. Transport

TCP/UDP, tho UDP is preferred over TCP in games since it's much faster and we don't care about minor package loss.

#### 5. Network, 6. Data Link, 7. Physical

Yes.



## 3 IP addresses, `struct`s and data munging

https://beej.us/guide/bgnet/html/split/ip-addresses-structs-and-data-munging.html

### 3.1 IP address version 4 and 6

IPv4 32 bits: 192.0.2.111
IPv6 128 bits: 2001:db8:c9d2:12::51

IPv6 super cool.


### 3.2 Byte ordering

"Big-Endian" writes bytes in correct order and is called "Network Byte Order".
"Little-Endian" writes bytes in a reverse order and is called "Host Byte Order".
You can convert 2 types of numbers `short` (2 bytes) and `long` (4 bytes).

| Function | Description |
| -------- | ----------- |
| htons()  | `h`ost `to` `n`etwork `s`hort |
| htonl()  | `h`ost `to` `n`etwork `l`ong |
| ntohs()  | `n`etwork `to` `h`ost `s`hort |
| ntohl()  | `n`etwork `to` `h`ost `l`ong |


### 3.3 `structs`s

Socket descriptor is just `int`.

`addrinfo` is used to prep the socket address structures for subsequent use, host name and service name lookups.
```c
struct addrinfo {
    int              ai_flags;     // AI_PASSIVE, AI_CANONNAME, etc.
    int              ai_family;    // AF_INET, AF_INET6, AF_UNSPEC
    int              ai_socktype;  // SOCK_STREAM, SOCK_DGRAM
    int              ai_protocol;  // use 0 for "any"
    size_t           ai_addrlen;   // size of ai_addr in bytes
    struct sockaddr *ai_addr;      // struct sockaddr_in or _in6
    char            *ai_canonname; // full canonical hostname

    struct addrinfo *ai_next;      // linked list, next node
};
```

`getaddrinfo()` will return a pointer to a linked list of these structures.

`ai_family` - you can force it to use IPv4 (`AF_INET`), or IPv6 (`AF_INET6`), or whatever possible `AF_UNSPEC`
`ai_next` - points at the next element

`sockaddr` holds socket information.
```c
struct sockaddr {
    unsigned short    sa_family;    // address family, AF_xxx
    char              sa_data[14];  // 14 bytes of protocol address
};
```

#### 3.3.1 IPv4 specific

`sockaddr_in` holds IPv4 socket information.
```c
struct sockaddr_in {
    short int          sin_family;  // Address family, AF_INET
    unsigned short int sin_port;    // Port number
    struct in_addr     sin_addr;    // Internet address
    unsigned char      sin_zero[8]; // Same size as struct sockaddr
};
```

Then using it:
- `sin_zero` must be set to all 0s with `memset()`
- `sin_family` should be set to `AF_INET`
- `sin_port` must be in "Network Byte Order" (by using `htons()`)

`in_addr` - internet adress.
```c
struct in_addr {
    uint32_t s_addr; // that's a 32-bit int (4 bytes)
};
```

`sin_addr.s_addr` references the 4-dyte IP address (in "Network Byte Order").

#### 3.3.2 IPv6 specific

```c
struct sockaddr_in6 {
    u_int16_t       sin6_family;   // address family, AF_INET6
    u_int16_t       sin6_port;     // port, Network Byte Order
    u_int32_t       sin6_flowinfo; // IPv6 flow information
    struct in6_addr sin6_addr;     // IPv6 address
    u_int32_t       sin6_scope_id; // Scope ID
};

struct in6_addr {
    unsigned char   s6_addr[16];   // IPv6 address
};
```

#### 3.3.3 Family independent

`sockaddr_storage` can hold both IPv4 and IPv6 socket information.
```c
struct sockaddr_storage {
    sa_family_t  ss_family;     // address family

    // all this is padding, implementation specific, ignore it:
    char      __ss_pad1[_SS_PAD1SIZE];
    int64_t   __ss_align;
    char      __ss_pad2[_SS_PAD2SIZE];
};
```


### 3.4 IP address

`inet_pton()` (`p`resentation `to` `n`etwork) converts IP address in numbers-and-dots notation into ether a `in_addr` or a `in6_addr` `struct`:
```c
struct sockaddr_in sa;   // IPv4
struct sockaddr_in6 sa6; // IPv6

inet_pton(AF_INET, "10.12.110.57", &(sa.sin_addr));
inet_pton(AF_INET6, "2001:db8:63b3:1::3490", &(sa6.sin6_addr));
```

`inet_pton()` returns -1 or 0 then error or address is messed up.

`inet_ntop()` (`n`etwork `to` `p`resentation):
```c
// IPv4:

char ip4[INET_ADDRSTRLEN];  // space to hold the IPv4 string
struct sockaddr_in sa;      // pretend this is loaded with something

inet_ntop(AF_INET, &(sa.sin_addr), ip4, INET_ADDRSTRLEN);

printf("The IPv4 address is: %s\n", ip4);


// IPv6:

char ip6[INET6_ADDRSTRLEN]; // space to hold the IPv6 string
struct sockaddr_in6 sa6;    // pretend this is loaded with something

inet_ntop(AF_INET6, &(sa6.sin6_addr), ip6, INET6_ADDRSTRLEN);

printf("The address is: %s\n", ip6);
```



## 4 Jumping from IPv4 to IPv6

https://beej.us/guide/bgnet/html/split/jumping-from-ipv4-to-ipv6.html
