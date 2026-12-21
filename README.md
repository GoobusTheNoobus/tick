# tick

A plain/minimal work timer that runs in the terminal, written in C++20 and built
using Makefiles. The project is incomplete, meaning bugs should be expected and
much more features are waiting to come.

> [!NOTE]
> Tick is only supported on Unix systems at the moment.

## Features

- ASCII timer
- Adapts to the center of the terminal

## Building

Requirements:

- Git (to clone, if you don't have Git, downloading and extracting is also fine)
- GNU make
- C++20 compiler  

```bash
git clone https://github.com/GoobusTheNoobus/tick 
cd tick 
make 
```

This should build into `build/tick`.

## How to use

The basic usage format is this: `tick <minutes> [OPTIONS]`.

| **Options** | **Descriptions** |
| --- | --- |
| --help, -h | print a help message |
| --version, -v | print the version |

There isn't a lot supported so far. Chaining shorthand options is supported.
For example: `tick -hv` is equivalent to `tick -h -v` which is equivalent to
`tick --help --version`.
