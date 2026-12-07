# Mechazilla

I am too broke right now for a mechanical keyboard so I wanted to make a way to
simulate the sounds of whatever mechanical keyboard on any arbitrary
scissor-switch keyboard.

Mechazilla is a cool monster, and it's what immediately came to mind when I was
thinking of a name. Plus I bet Mechazilla was written in C.

## playback loop steps

1. find and open file descriptor (fd) where keyboard events go
2. kick off listener loop
    a. read what appears from fd into `input_event` struct buffer/var
    b. if `input_event` `type` is `EV_KEY` or `value` is 0 or 1, do a switch on
       `code` and assign to a `SoundId` var:
        - `code` for one of backspace, space, tab, or shift, then play
          respective sound in the preloaded by miniaudio for up or down
          depending on `value`
        - default case is to randomly choose one of the generic sounds for
          generic keys
    c. use `SoundId` var to play selected audio

## TODO

general:

- [ ] add `install` make rule for adding the daemon
- [ ] make `cherry` sounds downloadable from github repo
- [ ] figure out how auto build depending on OS platform

linux:

- [ ] streamline the process of adding the user to the `input` group so
  mechazilla can properly read keyboard file descriptor.
- [ ] add makefile rule for adding and configuring the mechazilla daemon

macOS:

- [ ] lol build the support for it
