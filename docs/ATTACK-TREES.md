# Attack Trees (excerpt)

- Goal: Disrupt availability
  - Flood requests -> Mitigate with rate limits and timeouts
  - Oversized payloads -> Mitigate with caps and schema validation
- Goal: Tamper results
  - Malformed map files -> Mitigate with strict parsers + fuzz
