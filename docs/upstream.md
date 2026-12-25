# Upstream

`src/`, `brain/`, most of `tools/` and most of `docs/` come from [wasdhjklxyz/lb1](https://github.com/wasdhjklxyz/lb1),
GPL-3.0, merged with its full history so that every author is credited and later work can be merged. Its engine code in
turn leans on [opensaga](https://opensaga.dev/)'s decompilations; `docs/credits.md` has the full list.

## Merging later work

```sh
git remote add upstream https://github.com/wasdhjklxyz/lb1    # once
git fetch upstream
git merge upstream/main
```

Then run the three checks in `AGENTS.md`, set `upstream_commit` in `target.toml` and commit.

Files that conflict, and what to do:

| file | keep |
|---|---|
| `README.md`, `AGENTS.md` | ours. Copy upstream's version over `docs/upstream-readme.md` or `docs/matching-agents.md` |
| `.github/workflows/check.yml` | ours, unless upstream changed how the check itself runs |
| other files under `.github/` | delete them again: they run upstream's bot, claims and website |
| a function both sides matched | either: the bytes are the same. Prefer the one with better names |

Use a merge commit, never a squash: a squash drops the authorship and makes the next merge conflict everywhere.
