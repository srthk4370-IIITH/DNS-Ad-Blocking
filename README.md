# DNS Ad Blocker

A DNS resolver in C++ that answers queries itself when the name is on a blocklist, and forwards everything else upstream. Point a machine at it and the ads never resolve, so nothing has to be blocked in the browser.

About 236,000 tracker and ad domains are compiled into the binary, so there is no list to fetch at startup and no file to keep in sync.

## How it works

```
client ──udp──> 127.0.0.2:5353 ──┬── on the blocklist ──> answered with 0.0.0.0 or ::
                                 └── everything else ───> 1.1.1.1:53
```

- `main.cpp` binds a UDP socket and loops on `recvfrom`.
- `dns.cpp` parses the question section and builds the response.
- `blocklist.cpp` holds the domain set, hashed into an `unordered_set<string>`.
- `upstream.cpp` forwards unmatched queries to Cloudflare and relays the answer back.

## Build

Needs a POSIX environment with the BSD socket API. On Windows use WSL.

```bash
g++ -O2 -o dnsblock main.cpp dns.cpp blocklist.cpp upstream.cpp
./dnsblock
```

The blocklist is large, so the first compile takes a while.

## Use it

The resolver listens on `127.0.0.2:5353`. Test a blocked name and a normal one:

```bash
dig @127.0.0.2 -p 5353 ads.01film.cc
dig @127.0.0.2 -p 5353 example.com
```

To send a whole machine through it, set `127.0.0.2` as the system DNS server. That needs port 53, so change `PORT` in `config.h` and run as root.

## Configuration

| Where | What |
|---|---|
| `config.h` | listening port, currently 5353 |
| `upstream.cpp` | upstream resolver, currently 1.1.1.1 |
| `blocklist.cpp` | the blocked domains, one per line in the raw string |

## Status

Works over UDP. Blocked A and AAAA queries get a null address, and other blocked types get an empty answer. TCP fallback and caching are not implemented yet.
