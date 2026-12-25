# LEGO Batman 1 decompilation

C and C++ source for **LEGO Batman: The Videogame** (PC, 2008; the Steam build) that compiles to the original
executable's exact bytes with the original compiler.

**[Status](STATUS.md)** · [Roadmap](docs/roadmap.md) · [How to work here](AGENTS.md) · [The binary](docs/recon.md)

Nearly every game function matches. What's missing is the rest of a program: the global variables and their values,
declarations that agree between files, and a link. Until then the source can be read and checked but not played.

## Check it yourself

On Linux, without the game:

```sh
git clone https://github.com/lizardpeter/lego-batman-1-decomp && cd lego-batman-1-decomp
make vc8 dxsdk
TZ=UTC python3 tools/manifest.py verify -s
```

`make vc8 dxsdk` downloads Visual C++ 2005 SP1 and the August 2007 DirectX SDK and checks their hashes.
[docs/setup.md](docs/setup.md) lists the tools it needs.

## Where this comes from

The decompilation is the work of [wasdhjklxyz/lb1](https://github.com/wasdhjklxyz/lb1) and its contributors, merged
here with its history. It builds on [opensaga](https://opensaga.dev/)'s decompilations of LEGO Star Wars: The Complete
Saga, which shares the engine. See [docs/credits.md](docs/credits.md) and [docs/upstream.md](docs/upstream.md).

Licensed under the [GNU GPL v3](LICENSE). Not affiliated with TT Games, Warner Bros., DC or the LEGO Group. No game
files are included.
