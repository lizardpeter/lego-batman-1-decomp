"""The debug information of a compiled Direct3D 9 shader, and what another source path does to it.

The game has 32 pixel shaders that were compiled with debug information, which starts with the path of the source. In
GOG's exe that is d:\\Projects\\nu2api\\nu3d\\Shaders\\deferredFilter.hlsl. The target was built in the folder that its
__FILE__ strings name, so its shaders are 28 bytes longer, and every offset in the block moves with them. moved() makes
that change. For all 32 the length then fits the room between the target's variables, and the zeros of the target's
records are where they should be.

The block (all offsets are from its start): size, creator, 0, file count, files, line count, lines, symbol count,
symbols, entry point. A line is (file, line, offset of the instruction), a symbol (parent, name, type, count, data), a
type (class and type, rows and columns, elements and members, members), a member (name, type).
"""
import struct

GOG = rb"d:\Projects\nu2api\nu3d\Shaders\deferredFilter.hlsl"
STEAM = rb"c:\tt\legobatman1_clean\batman_resub2\nu2api\nu3d\Shaders\deferredFilter.hlsl"
HEADER = 40


def word(data, at):
    return struct.unpack_from("<I", data, at)[0]


def length(data):
    """How long the shader at the start of data is, or None if there is none."""
    if data[2:4] not in (b"\xfe\xff", b"\xff\xff"):
        return None
    at = 4
    while at + 4 <= len(data):
        token = word(data, at)
        if token == 0xffff:
            return at + 4
        at += 4 + 4 * (token >> 16 & 0x7fff if token & 0xffff == 0xfffe else token >> 24 & 15)
    return None


def padded(path):
    return path + b"\0" + b"\xab" * (-(len(path) + 1) % 4)


def moved(shader, old=GOG, new=STEAM):
    """The same shader compiled from the source at another path; None if it has no debug information from the old one."""
    old, new = padded(old), padded(new)
    if shader[8:12] != b"DBUG" or not shader[12 + HEADER:].startswith(old):
        return None
    end = 8 + 4 * (word(shader, 4) >> 16)
    block = bytearray(shader[12:end])
    files, lines, symbols = word(block, 16), word(block, 24), word(block, 32)
    offsets = {4, 16, 24, 32} | ({36} if word(block, 36) else set())
    offsets |= {files + 4 * i for i in range(1, word(block, 12))}
    offsets |= {lines + 8 * i + 4 for i in range(word(block, 20))}
    types = []
    for symbol in range(symbols, symbols + 20 * word(block, 28), 20):
        offsets |= {symbol + k for k in (0, 4, 8, 16) if word(block, symbol + k)}
        types.append(word(block, symbol + 8))
    while types:
        kind = types.pop()
        if (count := word(block, kind + 8) >> 16) and kind + 12 not in offsets:
            offsets.add(kind + 12)
            for member in range(word(block, kind + 12), word(block, kind + 12) + 8 * count, 8):
                offsets |= {member, member + 4}
                types.append(word(block, member + 4))
    for at in offsets:
        struct.pack_into("<I", block, at, word(block, at) + len(new) - len(old))
    block[HEADER:HEADER + len(old)] = new
    return shader[:4] + struct.pack("<I", (len(block) + 4) // 4 << 16 | 0xfffe) + b"DBUG" + bytes(block) + shader[end:]
