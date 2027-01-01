*PROJECT WORK IN PROGRESS*

# [Logate-HDL] Custom HDL to Scrap Mechanic Logic Gates

A custom Hardware Description Language (HDL) and compiler written in **C** that synthesizes high-level digital logic into a gate-level netlist and exports it as an **Scrap Mechanic blueprint JSON** file.

---

## Why I Built This
I wanted to explore compiler design and digital logic synthesis from scratch without relying on existing toolchains. All of this while targeting *Scrap Mechanic* logic gates turned abstract boolean expressions into physical, testable circuits I could actually wire up and debug in-game. Furthermore I wanted to elegantly remove the need to wire logic gates to each other by hand in-game to create CPUs and other massive logical circuits.

## How It Works
```text
[source.LHDL] → Preprocessor & File Dependency Resolving -> Lexer & Parser -> AST -> Netlist -> Scrap Mechanic Blueprint JSON file
