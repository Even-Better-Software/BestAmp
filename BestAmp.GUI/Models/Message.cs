// [WO] GUI message
namespace BestAmp.GUI.Models;

public enum GUIMessageType
{
    Info,
    Error
}

public class Message(string c, GUIMessageType t = GUIMessageType.Info)
{
    public string Content = c;
    public GUIMessageType GMType = t;
}
