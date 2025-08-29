# systemd units

- Copy `hypergrid-serve.service` to `/etc/systemd/system/`.
- Create user/group `hypergrid` with no shell.
- `sudo systemctl daemon-reload && sudo systemctl enable --now hypergrid-serve`.
