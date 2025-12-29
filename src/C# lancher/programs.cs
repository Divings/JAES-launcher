using System;
using System.Diagnostics;
using System.IO;

class Program
{
    static int Main(string[] args)
    {
        // APPDATA 取得（例: C:\Users\user\AppData\Roaming）
        string appData = Environment.GetFolderPath(
            Environment.SpecialFolder.ApplicationData
        );

        // --cwd 処理
        for (int i = 0; i < args.Length - 1; i++)
        {
            if (args[i] == "--cwd")
            {
                Directory.SetCurrentDirectory(args[i + 1]);
                i++; // skip dir
            }
        }

        // 秘密鍵パス: %APPDATA%\JAES\key\private.pem
        string keyPath = Path.Combine(
            appData, "JAES", "key", "private.pem"
        );

        if (!File.Exists(keyPath))
        {
            Console.Error.WriteLine(
                "The private key cannot be found.\n" +
                "Generating a new key pair.\n" +
                "※ Existing encrypted data will no longer be decryptable."
            );
        }

        var psi = new ProcessStartInfo
        {
            FileName = "java",
            Arguments = "-Xmx1g -jar \"./JAES.jar\" " + string.Join(" ", args),
            UseShellExecute = false
        };

        var proc = Process.Start(psi);
        proc.WaitForExit();
        return proc.ExitCode;
    }
}
