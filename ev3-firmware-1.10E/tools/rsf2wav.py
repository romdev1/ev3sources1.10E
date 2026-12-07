"""
.rsf -> .wav converter for EV3 1.10E sound files.

Format, recovered from the files and from libc_sound.so:

    +0  u8   format      1
    +1  u8   reserved    0
    +2  u16  payload length, big endian
    +4  u32  marker      0x0000401F in every file shipped with 1.10E
    +8  ...  raw 8 bit unsigned PCM, 0x80 = silence

The payload is NOT IMA ADPCM.  libc_sound has an ADPCM path
(cSoundGetAdPcmValue) that it takes when the stream format word equals
0x0101; the .rsf files carry 0x0001 there, so they go through the plain
"read bytes and hand them to the driver" branch.  Decoding them as ADPCM
saturates 47 % of the samples, which is a quick way to tell the two
apart.

Sample rate: d_sound arms its timer with 0x1E848 ns = 125 us = 8000 Hz.

The brick feeds the bytes straight into the PWM duty register
(d_sound: eHRPWM0[10] = Level * Sample), so what you hear is the
waveform with its DC removed; that is exactly what this converter writes.

Usage:
    python tools/rsf2wav.py                 # convert every .rsf into audio/
    python tools/rsf2wav.py <in.rsf> <out.wav>
"""
import glob
import os
import struct
import sys
import wave

SAMPLE_RATE = 8000
MARKER = 0x401F
SILENCE = 0x80


def parse(path):
    d = open(path, "rb").read()

    if len(d) < 8:
        raise ValueError("file too short")

    fmt = d[0]
    length = struct.unpack_from(">H", d, 2)[0]
    marker = struct.unpack_from("<I", d, 4)[0]

    if fmt != 1:
        raise ValueError("unknown format byte %d" % fmt)
    if length != len(d) - 8:
        raise ValueError("length field %d does not match payload %d"
                         % (length, len(d) - 8))

    return d[8:8 + length], marker


def to_wav(samples, path):
    """8 bit unsigned PCM (0x80 = silence) -> 16 bit signed PCM."""
    frames = bytearray()
    for s in samples:
        v = (s - SILENCE) * 256
        v = max(-32768, min(32767, v))
        frames += struct.pack("<h", v)

    w = wave.open(path, "wb")
    w.setnchannels(1)
    w.setsampwidth(2)
    w.setframerate(SAMPLE_RATE)
    w.writeframes(bytes(frames))
    w.close()


def stats(samples):
    n = len(samples)
    if n == 0:
        return "empty"
    lo, hi = min(samples), max(samples)
    mean = sum(samples) / float(n)
    return ("%d samples (%.2f s)  range %d..%d  mean %.1f"
            % (n, n / float(SAMPLE_RATE), lo, hi, mean))


def main():
    if len(sys.argv) == 3:
        payload, marker = parse(sys.argv[1])
        to_wav(payload, sys.argv[2])
        print("%s -> %s" % (sys.argv[1], sys.argv[2]))
        print("  " + stats(payload))
        return 0

    outdir = "audio"
    os.makedirs(outdir, exist_ok=True)

    files = sorted(glob.glob("rootfs/home/root/lms2012/sys/ui/*.rsf"))
    if not files:
        print("no .rsf files found")
        return 1

    print("%-20s %8s  %s" % ("file", "wav", "content"))
    for p in files:
        payload, marker = parse(p)
        name = os.path.splitext(os.path.basename(p))[0]
        wav = os.path.join(outdir, name + ".wav")
        to_wav(payload, wav)
        print("%-20s %8d  %s" % (name, os.path.getsize(wav), stats(payload)))
        if marker != MARKER:
            print("    warning: marker 0x%08X, expected 0x%08X" % (marker, MARKER))

    return 0


if __name__ == "__main__":
    sys.exit(main())
