using System.Runtime.InteropServices;
namespace CFamily.Managed;
public static class NativeArithmetic
{
    [DllImport("cfamily_native", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern int cf_add_i32(int a, int b, ref int result);
    [DllImport("cfamily_native", CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern int cf_mul_i32(int a, int b, ref int result);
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
