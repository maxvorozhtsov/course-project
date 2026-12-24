namespace CourierService;

public static class OrderAudit
{
    public static string Describe(Money money)
    {
        return $"внутренний аудит (доступ internal в пределах сборки): {money.RawKopecks} коп. = {money}";
    }
}
