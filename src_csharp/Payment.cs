namespace CourierService;

public abstract record Payment;

public sealed record Cash(Money Amount) : Payment;

public sealed record Card(Money Amount, string LastDigits) : Payment;

public sealed record Waiver(string Reason) : Payment;
