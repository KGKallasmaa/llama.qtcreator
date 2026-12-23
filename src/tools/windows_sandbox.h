// Windows sandbox backend for the chat tools, built on Microsoft MXC
// (wxc-exec.exe): the command runs in a process container seeing only the granted paths, no network.
#pragma once

#include <QProcessEnvironment>
#include <QString>
#include <QStringList>

namespace LlamaCpp::Tools {

/// Result of building the Windows sandbox wrapper.
struct WindowsSandboxSpec
{
    QString program; // wxc-exec executable; empty when \a error is set
    QStringList arguments; // wrapper arguments; complete - the command line is
    // embedded in the sandbox configuration, nothing follows
    QString error; // actionable, non-empty on failure
};

/// Result of locating the installation root of the sandboxed shell.
struct ShellInstallRoot
{
    QString root; // the directory granted read-only; empty when \a error is set
    QString error; // actionable, non-empty when the shell is not recognized
};

/// The installation root of a niubash, Git for Windows or MSYS2 bash. On
/// Windows the root must look like such an install and not be a drive root,
/// the Windows dir, or cover the user profile; anything else fails closed.
ShellInstallRoot windowsShellInstallRoot(const QString &shellPath);

/// Whether the bash at \a shellPath can initialize inside the Windows sandbox:
/// niubash always can (no MSYS2 runtime); Git for Windows needs 2.98 or newer,
/// where the MSYS fork()/ASLR conflict was fixed (microsoft/mxc#1061, #1729).
/// Older Git Bash, plain MSYS2 and unrecognized installs cannot (fail closed).
/// Always true off Windows.
bool bashRunsInSandbox(const QString &shellPath);

/// Quotes a single argument for a Windows command line (the MSVCRT
/// CreateProcessW rules): quote if it has whitespace or quotes, double
/// backslashes before a quote, and escape embedded quotes.
QString quoteWindowsArgument(const QString &argument);

/// Builds the `wxc-exec --config-base64` wrapper confining \a commandLine
/// run in \a cwd (cwd and temp writable, the shell's tree and system dir
/// readable, no network). \a env is the command's environment; \a timeoutMs is the backstop timeout.
WindowsSandboxSpec windowsSandboxSpec(const QString &cwd,
                                      const QProcessEnvironment &env,
                                      const QString &commandLine,
                                      int timeoutMs,
                                      const QString &shellPath);

/// Like windowsSandboxSpec(), but for an MCP server command: the command's
/// own installation root is granted read-only; the shell live probe is skipped.
WindowsSandboxSpec windowsMcpSandboxSpec(const QString &cwd,
                                         const QProcessEnvironment &env,
                                         const QString &program,
                                         const QStringList &args);

} // namespace LlamaCpp::Tools
