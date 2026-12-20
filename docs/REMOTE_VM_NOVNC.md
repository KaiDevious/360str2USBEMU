# Browser-accessible 360str2EMU host (noVNC)

**Status: architecture and deployment requirements only. No VM has been provisioned and no remote session is currently online.**

## Goal

Allow a user on a browser-only device (including Xbox Edge) to control a remote computer running 360str2EMU. The browser displays the remote desktop and sends keyboard/mouse input; the emulator and its Xbox 360 guest execute on the remote host.

noVNC is suitable for the browser-access layer. It is not an emulator, a virtual machine provider, or a way to turn GitHub Actions runners into persistent desktops.

## Proposed architecture

```text
Xbox Series X / Edge
        |
        | HTTPS page + secure WebSocket
        v
noVNC web client
        |
        v
Authenticated TLS gateway / WebSocket proxy
        |
        v
VNC server on a persistent GPU-capable VM
        |
        +-- Windows desktop session
        +-- 360str2EMU build
        +-- user-provided, legally obtained Dashboard/game files
        +-- persistent virtual storage and emulator configuration
```

The VNC server and noVNC's WebSocket proxy must run on the VM (or on a trusted gateway with a private route to it). A normal VNC TCP endpoint is not directly a browser WebSocket endpoint; noVNC needs a WebSocket-to-VNC proxy such as websockify.

## Host requirements

The current project CI builds a Windows x64 application. Therefore the first remote-host target should be a persistent Windows x64 VM, not an assumed Linux container. Before choosing a provider, verify that it offers:

- Windows x64 with an interactive desktop session.
- A GPU and graphics driver/API supported by the exact 360str2EMU/Xenia build.
- Hardware virtualization and sufficient CPU/RAM for the workload.
- Persistent disk for emulator settings and user-supplied files.
- A way to install and keep a VNC server and the noVNC/websockify gateway running.
- Network access suitable for a private, authenticated browser connection.

A CPU-only VM may be useful for desktop or launcher testing, but must not be advertised as capable of playable Xbox 360 emulation. GPU passthrough/virtual GPU availability and performance vary by provider and VM size.

## Security requirements (must be met before exposing a session)

- Never expose raw VNC (normally TCP 5900) to the public internet.
- Put the noVNC page and WebSocket behind HTTPS/WSS and an authenticated gateway (for example, an identity-aware access proxy or VPN).
- Require strong, unique credentials; do not put passwords, tokens, or private keys in this repository, browser URLs, or client-side JavaScript.
- Restrict the VNC listener to loopback or a private network.
- Use a dedicated, non-administrator desktop account for the session.
- Keep the VM patched; restrict inbound ports; log access; provide a way to stop the VM and revoke sessions.
- Treat the remote desktop as full access to that VM. Do not connect it to personal accounts or store unrelated secrets there.

## Runtime and data boundaries

- The remote desktop runs the emulator; noVNC only transports display and input.
- Dashboard execution is still subject to the current Dashboard launch and XAM compatibility limitations documented in [DASHBOARD_LAUNCH.md](DASHBOARD_LAUNCH.md).
- This does not implement retail NAND/firmware boot or guarantee that a Dashboard version works.
- Do not place Microsoft firmware, Dashboard packages, NAND dumps, console keys, or game dumps in this repository or build artifacts. Users must supply data they are legally entitled to use.
- Use a persistent data volume/disk for user files; do not store them in an ephemeral CI workspace.
- GitHub Actions runners are temporary build/test machines. They are not the interactive VM and must not host a persistent noVNC service.

## Delivery stages

1. **Build validation:** produce a known-good Windows emulator artifact from a successful full CI run. The current workflow's success is not itself proof that the Dashboard launcher has runtime compatibility.
2. **Host selection:** select a provider/VM size with Windows x64, supported GPU acceleration, persistent storage, and acceptable cost. No provider has been selected or provisioned yet.
3. **Desktop access:** install and validate a VNC server on the VM; run noVNC + websockify behind authenticated HTTPS/WSS. Verify keyboard, mouse, scaling, reconnect, and Xbox Edge compatibility.
4. **Emulator deployment:** transfer the verified build to the VM, launch it in the desktop session, and test ordinary application startup before testing a user-supplied Dashboard XEX.
5. **Guest validation:** record Dashboard version, emulator commit, host GPU/driver, logs, rendering, input, audio, and XAM behavior in [DASHBOARD_COMPATIBILITY.md](DASHBOARD_COMPATIBILITY.md).
6. **Session lifecycle:** add explicit start/stop controls, idle shutdown, persistent storage, and recovery after VM restart.

## Why not run this in GitHub Actions?

GitHub-hosted runners are disposable CI workers. They are suitable for compiling and testing code, but they are not a persistent remote desktop service; jobs end and their machines are discarded. A self-hosted runner or cloud VM could be persistent, but it would need separate provisioning, GPU support, authentication, patching, monitoring, and cost controls.

## Current blockers

- No persistent VM/provider has been selected or created.
- No GPU-capable Windows host is attached to this project.
- The Dashboard launch path has not yet been runtime-tested in this fork.
- A noVNC/VNC gateway has not been deployed or security-tested.
- Xbox Edge input/display compatibility has not yet been tested against a live session.

Do not publish a "Connect" URL until the host is running and the authenticated connection has been tested end-to-end.
