Smoke tests can live here. A suggested pattern is to launch
`scripts/run_echo_server.py` in the background, execute `./embed`, and
assert on the subprocess output. Keep tests hermetic so they run inside
the existing sandbox without extra services.
