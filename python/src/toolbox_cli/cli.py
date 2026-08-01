"""Entry point for the toolbox CLI."""
import argparse


def main() -> None:
    parser = argparse.ArgumentParser(prog="toolbox")
    subparsers = parser.add_subparsers(dest="command")

    # Placeholder: register real subcommands here as scripts get extracted
    # from MBC/LBM, e.g.:
    # from toolbox_cli.commands import plot
    # plot.register(subparsers)

    args = parser.parse_args()
    if args.command is None:
        parser.print_help()


if __name__ == "__main__":
    main()