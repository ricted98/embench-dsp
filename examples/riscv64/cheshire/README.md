# Cheshire

Embench DSP on the [Cheshire](https://github.com/pulp-platform/cheshire) SoC.
This repository is expected at `sw/deps/embench-dsp` of a Cheshire checkout,
with `libcheshire.a` built.

```sh
make -C examples/riscv64/cheshire
```

The benchmarks end up in `bd-cheshire/src/<name>/<name>`. Override `CHS_SW_DIR`
to point at another Cheshire `sw` directory, and `OPT` or `MARCH` to change
the build. `printf` is routed to the Cheshire UART.

`start_trigger` and `stop_trigger` set and clear bit 0 of scratch register 8
around the timed region; `get_ccnt` returns its cycle count.
