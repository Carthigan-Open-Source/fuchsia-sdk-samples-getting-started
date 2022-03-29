# Echo Example

This directory contains a simple example using program arguments and environment
variables in [Component Framework](/docs/concepts/components/introduction.md).

## Running

Use `ffx component run` to launch this component into a restricted realm
for development purposes:

```bash
ffx component run fuchsia-pkg://fuchsiasamples.com/echo-example#meta/echo.cm
```

When the above command is run, you can see the following output with `ffx log`:

```
[echo] INFO: Hello, Alice, Bob, Spot!
```
