# Reproducible Build Notes

- Use `SOURCE_DATE_EPOCH`
- Avoid __DATE__/__TIME__
- Strip non-determinism from archives (order, timestamps, owners)
- See `verify/repro_check.sh` and `tools/source_tarball.sh`
