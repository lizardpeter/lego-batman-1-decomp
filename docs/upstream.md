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

## When both sides renamed

Upstream and this repository both rename and retype, so a plain merge has a conflict for nearly every shared name. What
works: find each function's and variable's name by its address in all three versions (merge base, ours, upstream), rename
all three to the best one, format them, and merge those. Then the conflicts left are real: a definition of ours against a
declaration of theirs, or two types for one parameter. The headers follow the definitions, and the checks decide the rest.
Take a name with evidence (Mac symbols) over one without, whichever side it is from.
