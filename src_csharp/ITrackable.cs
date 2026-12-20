namespace CourierService;

public interface ITrackable
{
    string GetTrackingCode();

    string GetTrackingStatus();

    bool IsTrackable { get; }
}
