namespace BestAmp.GUI.Models;

public class MsgList : List<Message>
{
    public const int MESSAGE_TIMEOUT_MS = 5000;

    public new void Add(Message m)
    {
        base.Add(m);
        _ = TimeoutMessage(m);
    }

    private async Task TimeoutMessage(Message m)
    {
        await Task.Delay(MESSAGE_TIMEOUT_MS);
        if (Contains(m))
        {
            Remove(m);
        }
    }
}