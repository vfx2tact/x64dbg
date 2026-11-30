#include <windows.h>

// Not executed; dis.branchexec only decodes these bytes against the thread flags.
// The encodings are identical on x86 and x64.
extern "C" __declspec(dllexport) const unsigned char gConditionalCode[] =
{
    0x0F, 0x44, 0xC1, // +0: cmovz eax, ecx
    0x0F, 0x94, 0xC0, // +3: setz al
    0xDA, 0xC9,       // +6: fcmove st(0), st(1)
    0x8B, 0xC1,       // +8: mov eax, ecx
    0x74, 0x00,       // +10: jz +0
};

extern "C" __declspec(dllexport) __declspec(noinline) void Ready()
{
    Sleep(0);
}

int main()
{
    Ready();
    return 0;
}
