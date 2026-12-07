# Mechazilla

I am too broke right now for a mechanical keyboard so I wanted to make a way to
simulate the sounds of whatever mechanical keyboard on any arbitrary
scissor-switch keyboard.

Mechazilla is a cool monster, and it's what immediately came to mind when I was
thinking of a name. Plus I bet Mechazilla was written in C.

## Building

It's pretty simple if you read the Makefile. But in case you don't:

```bash
# release build
make

# debug build
make debug

# run w/o daemonization
make run
make run debug

# clean everything in build/
make clean
```

Now that said, there are certain things you have to do to be able to actually
have Mechazilla work. You won't be able to open the actual keyboard input
device.

### Linux

Run the following in your terminal.

```bash
sudo usermod -aG input $USER
```

And then sign-out and back in.

### macOS

Coming soon

### Windows

Coming not as soon

## Daemonization

I'm still building Mechazilla to be OS agnostic, so this section is largely
incomplete. I main Fedora so I just got the linux portion "done" right now.

The reason you'd want to do this is so you don't have to leave `make run` going
in a terminal somewhere. It instead will make Mechazilla run as a background
process managed by your service manager. It'll work all the time. Each OS'
service file for the daemon is in `daemon/`.

But the process is really simple, literally just run:

```bash
make install
```

That will compile the release build, put it and the respective service files in
the right places, and call each platform's respective system manager
automatically. And just as easy as installing, you uninstall the daemon by
running:

```bash
make uninstall
```

Which basically just reverses what the install did.

### Linux

Linux uses `systemctl` to manage Systemd. So when you run `make install`, you're
calling a series of `install` and `systemctl` commands.
`daemon/mechazilla.service` is the new-style daemon config file if you're
interested.

### macOS

Coming soon

### Windows

Coming not as soon

## playback loop steps

1. find and open file descriptor (fd) where keyboard events go
2. kick off listener loop
    a. read what appears from fd into `input_event` struct buffer/var
    b. if `input_event` `type` is `EV_KEY` and `value` is 0 or 1, do a switch on
       `code` and assign to a `SoundId` var:
        - `code` for one of backspace, space, tab, or shift, then play
          respective sound in the preloaded by miniaudio for up or down
          depending on `value`
        - default case is to randomly choose one of the generic sounds for
          generic keys
    c. use `SoundId` var to play selected audio

## TODO

general:

- [ ] standardize and then explain the process of adding more sounds
- [ ] see about a programmatic way of finding input keyboard file descriptor
- [ ] add `install` make rule for adding the daemon
- [ ] make `cherry` sounds downloadable from github repo
- [ ] figure out how auto build depending on OS platform
- [ ] plan out solid way to swap out keyboard sounds. at runtime too maybe?
- [ ] make `make install` platform agnostic

linux:

- [ ] streamline the process of adding the user to the `input` group so
  mechazilla can properly read keyboard file descriptor.
- [x] add makefile rule for adding and configuring the mechazilla daemon

macOS:

- [ ] lol build the support for it

windows:

- [ ] lol build the support for it
