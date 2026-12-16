using System.Runtime.InteropServices;
namespace CFamily.Managed;
public static class NativeArithmetic
{
    [DllImport("cfamily_native", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern int cf_add_i32(int a, int b, ref int result);
    [DllImport("cfamily_native", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern int cf_mul_i32(int a, int b, ref int result);
    [DllImport("cfamily_native", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern uint cf_checksum([In] byte[]? data, nuint length);
    /// <summary>Compute the native FNV-1a checksum. This is not a cryptographic hash.</summary>
    public static uint Checksum(byte[] data)
    {
        ArgumentNullException.ThrowIfNull(data);
        return cf_checksum(data.Length == 0 ? null : data, (nuint)data.Length);
    }
    public static bool TryAdd(int a, int b, out int result)
    {
        result = 0;
        return cf_add_i32(a, b, ref result) == 1;
    }
    public static bool TryMultiply(int a, int b, out int result)
    {
        result = 0;
        return cf_mul_i32(a, b, ref result) == 1;
    }
}
