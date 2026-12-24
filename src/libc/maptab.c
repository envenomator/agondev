// Legacy __maptab flags. The public ctype routines classify characters separately.
// Only NUL has the control bit. Non-whitespace controls and DEL use the
// punctuation bit, and the hex bit marks only the letters A-F and a-f.
enum {
    Decimal = 0x01,
    Punctuation = 0x02,
    Lower = 0x04,
    Upper = 0x08,
    HexLetter = 0x10,
    Space = 0x20,
    Whitespace = 0x40,
    Control = 0x80
};

const unsigned char __maptab[128] = {
    [0] = Control,
    [1 ... 8] = Punctuation,
    ['\t' ... '\r'] = Whitespace,
    [14 ... 31] = Punctuation,
    [' '] = Whitespace | Space,
    ['!' ... '/'] = Punctuation,
    ['0' ... '9'] = Decimal,
    [':' ... '@'] = Punctuation,
    ['A' ... 'F'] = Upper | HexLetter,
    ['G' ... 'Z'] = Upper,
    ['[' ... '`'] = Punctuation,
    ['a' ... 'f'] = Lower | HexLetter,
    ['g' ... 'z'] = Lower,
    ['{' ... 127] = Punctuation,
};
