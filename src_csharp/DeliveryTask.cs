namespace CourierService;

public sealed class DeliveryTask
{
    public string Recipient { get; set; } = string.Empty;

    public string Cargo { get; set; } = string.Empty;

    public int OverdueDays { get; set; }

    public bool Returned { get; set; }
}
