using System.Numerics;

namespace CourierService;

public static class OrderMath
{
    public static double Percent<T>(T part, T whole)
        where T : INumber<T>
    {
        if (T.IsZero(whole))
        {
            throw new DivideByZeroException("Percent: целое не может быть нулём.");
        }

        return 100.0 * double.CreateChecked(part) / double.CreateChecked(whole);
    }
}
