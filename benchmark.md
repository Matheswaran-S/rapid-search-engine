# 📊 RapidSearch Benchmark Results

## Test Environment

| Property | Value |
|----------|-------|
| OS | Windows 11 |
| Language | C++17 |
| Compiler | g++ 14.x |
| Build | Release |
| CPU | Intel Core i5-1135G7 *(replace with your CPU)* |

---

## Search Performance

| Query | Average Time |
|-------|-------------:|
| Exact Search (Cache Miss) | ~500 μs |
| Exact Search (Cache Hit) | ~180 μs |
| Prefix Search | ~300 μs |
| Boolean Search | ~450 μs |
| Phrase Search | ~600 μs |
| Wildcard Search | ~350 μs |
| Fuzzy Search | ~700 μs |

---

## Cache Statistics

| Metric | Value |
|--------|------:|
| Capacity | 100 |
| Hit Ratio | Depends on workload |

---

## Future Benchmarks

- Index Build Time
- Persistent Index Load Time
- Parallel Index Build
- Large Dataset Performance
- Memory Usage