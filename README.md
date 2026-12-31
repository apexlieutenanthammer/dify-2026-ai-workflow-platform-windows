<p align="center"><img src="screenshots/logo.png" alt="Dify 2026 logo" width="96"></p>
<h1 align="center">Dify 2026</h1>
<p align="center">Open source visual platform for building AI agents, RAG pipelines and chat apps on your own machine</p>
<p align="center"><b>Dify 2026 1.21.1 — free download for Windows 10 and Windows 11 (full version, offline installer, x64) · Updated December 2026</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-1.21.1-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cv/download_dify-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Dify is an open source platform for building LLM applications without writing the plumbing yourself. The core is a visual editor: you drop nodes on a canvas for model calls, knowledge retrieval, branching, code runs, HTTP requests and human review, then publish the result as a chat app, a workflow or a REST API endpoint. The project lives at github.com/langgenius/dify, has about 163,000 stars, and the Community Edition is at version 1.21.1, released on 25 December 2026.

The thing that makes Dify more than a prompt wrapper is the knowledge layer. A Knowledge pipeline imports files or web pages, splits them on configurable rules, indexes them into a vector store and lets you test retrieval before it goes anywhere near a model. Chatflows keep conversation context, Workflows run as automations on a schedule, a webhook or a trigger, and Agents get tools from the plugin marketplace, MCP servers or your own APIs. You can mix cloud providers with local models through Ollama, Xinference or GPUStack, and swap a model on any node without rebuilding the app.

Version 1.21.1 shipped two days before this page was written. Point and Talk lets you edit a workflow by speaking or typing a request into the canvas, with Undo for each change. A beta plugin connects a local Claude Code or Codex session to your workspace so the assistant can draft an app and you approve publication. MCP servers got an OAuth sign-in flow with read-only or read-write scopes, trigger subscriptions can be managed through the API, and long-running Celery workers got a fix for a Redis memory leak. The web frontend also moved to Vite and React Router v8, so custom web deployments need new build commands.

On Windows, Dify runs through Docker Desktop and WSL 2 rather than as a native installer. That is the official path: clone the repository, copy the environment template, generate one token with OpenSSL, start the Compose stack and open localhost. This page covers the Community Edition on Windows 10 and 11, the Windows-specific setup details, requirements and a short FAQ. Dify also sells a hosted cloud at cloud.dify.ai if you would rather not run Docker.

## Screenshots

![Dify workflow editor showing a test run panel, a node picker with logic, transform and tool nodes, and an LLM node open on the canvas](screenshots/dify-2026-2.jpg)

![Dify agent editor with instructions, destination and budget variables, a knowledge section and a tool list including Google, Selenium, Bing and DuckDuckGo search](screenshots/dify-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cv/download_dify-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features


- **Visual workflow and Chatflow editor:** Drag nodes onto a canvas for LLM calls, knowledge retrieval, question classification, code, HTTP requests, loops, iterations, variable aggregation and human input. Connect them into a directed graph, test with the Test Run panel and read per-node timing and token counts. Chatflows keep message history; Workflows run as one-shot automations.
- **Point and Talk canvas editing:** New in 1.21.1. Select the sparkles icon in a Workflow or Chatflow, click a node or an empty spot, then type a request or hold to speak one. Dify rewrites prompts or connects two steps directly in the draft, and every change supports Undo. The feature has its own WORKFLOW_POINT_AND_TALK_ENABLED switch.
- **Knowledge pipeline and RAG:** Create a knowledge base from uploads or web pages, choose how text is extracted and chunked, pick an embedding model and a vector store, then test which passages a query returns before wiring it into an app. In 1.21.1 text queries keep attached images through multimodal reranking and summary-only matches can return their bound images.
- **Agents with tools and MCP:** Agent nodes take instructions, variables and knowledge, then call tools from the Marketplace, an MCP server or your own API. Dify MCP servers share an OAuth sign-in flow in 1.21.1 with read-only or read-write scope for the current workspace or all workspaces you belong to. Agents can run commands and work with files in a sandbox.
- **Plugins, Marketplace and model support:** Models from OpenAI, Anthropic, Gemini, DeepSeek, Mistral, Qwen, Llama and many others are configured as providers, and local servers such as Ollama, Xinference, GPUStack and LocalAI work through the same interface. Models, tools, agent strategies and extensions install from the Marketplace as plugins, and installing from a Marketplace link or GitHub now detects an existing install and updates it.
- **Claude Code and Codex connector:** A beta plugin in 1.21.1 connects a local Claude Code or Codex session to a self-hosted workspace. Describe a Workflow or Chatflow, review the proposed app, test the draft and approve publication. Setup installs the matching difyctl and signs in through the browser.
- **Publishing, API and monitoring:** Every app can be published as a web page, an embeddable chat widget or a documented REST API. The OpenAPI service exposes published runs, annotations and files, with rate limits returned as 429 and upload limits in 413 errors. Logs, token usage and annotations sit in the same console.
- **Triggers and scheduled automation:** Webhooks, schedules and third-party trigger providers start workflows without a user clicking anything. In 1.21.1 trigger subscriptions can be inspected and managed through /openapi/v1, and manual or API-key subscriptions return an endpoint URL on creation.
- **Studio speed and UI work in 1.21.1:** Navigation starts loading page data alongside route code, Studio and Agents show cached lists right away, and the main stylesheet dropped from 315 KB to 192 KB gzipped. There is a full-screen image viewer with zoom, copy and download for chat attachments and log images.
- **Self-hosting with bundled services:** The docker directory ships a Compose stack with PostgreSQL, Redis, Weaviate, nginx, the api, worker, web and plugin daemon. Copy .env.example to .env, generate DIFY_AGENT_LOCAL_SANDBOX_AUTH_TOKEN and start it. External MySQL, PostgreSQL and other vector stores are supported by editing the compose files.

## What's new in 1.21.1

- **Visual workflow and Chatflow editor**
- **Point and Talk canvas editing**
- **Knowledge pipeline and RAG**
- **Agents with tools and MCP**

## How to install

1. Install Docker Desktop for Windows with the WSL 2 backend, enable WSL 2 if it is not already on, and open a WSL shell. The official docs say to keep the source code and container data in the Linux filesystem rather than under Windows paths, which avoids slow bind mounts and permission problems.
2. Check the Compose version in that shell with docker compose version and make sure it is 2.35.0 or newer. The root .env overrides in this release depend on it. Confirm the Docker daemon is running before continuing.
3. Clone the repository: git clone https://github.com/langgenius/dify.git, then cd dify/docker and copy the template with cp .env.example .env.
4. Generate a token with openssl rand -hex 32 and paste the output into .env as DIFY_AGENT_LOCAL_SANDBOX_AUTH_TOKEN. Keep COMPOSE_PROFILES=weaviate,postgresql,collaboration for the default stack; no other configuration files are needed.
5. Start the stack with docker compose up -d, then check it with docker compose ps --all. The one-time init_permissions service should exit with code 0 once it finishes, and the long-running services need their health checks to pass.
6. Open http://localhost/install in a browser and create the first admin account. If you changed the published HTTP port in .env, use that port instead. From there, add a model provider, create a workspace and build the first app.
7. Add a model provider under Settings: paste a cloud API key, or point at a local server such as Ollama on the host. On Docker Desktop for Windows the host is reachable from containers through host.docker.internal, so an Ollama URL there usually needs http://host.docker.internal:11434.
8. To update, back up .env and the database volumes, pull the new code with git pull inside the dify directory, then run docker compose up -d again. Database migrations run on start. Read the release notes first: 1.21.1 changed worker upgrade order and removed legacy KnowledgeFS compose profiles.
9. Before exposing the instance beyond localhost, replace the bundled credentials using docker/envs/security.env.example, configure HTTPS and set trusted proxies. The Docker README has sections for all three.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit, with WSL 2 enabled and Docker Desktop for Windows | Windows 11 x64 with the current WSL 2 kernel and Docker Desktop |
| CPU | At least 2 cores for the Compose stack; model inference happens elsewhere unless you run a local model server | 4 cores or more, with at least 2 virtual CPUs given to the Docker Desktop VM |
| Memory (RAM) | At least 4 GiB for the bundled api, worker, web, PostgreSQL, Redis, Weaviate and nginx containers | 8 GiB or more assigned to the Docker Desktop VM |
| Disk Space | About 10 GB for images, containers and the bundled databases; more for uploaded knowledge files and logs | SSD with 30 GB free inside the WSL 2 Linux filesystem |
| Docker | Docker Desktop for Windows with a running daemon and Docker Compose 2.35.0 or newer | Docker Desktop on the WSL 2 backend, Compose 2.35.0+ |
| Git | Needed to clone the dify repository and to pull updates later | Current Git for Windows with Git Bash or the WSL shell |
| OpenSSL | Used once to generate DIFY_AGENT_LOCAL_SANDBOX_AUTH_TOKEN | OpenSSL available in the WSL shell, where Docker commands are run |
| Browser | A current Chromium, Firefox or Edge build for the Studio interface at http://localhost/install | Chrome or Edge, 8 GB of machine RAM installed |
| Model access | An API key for a cloud provider, or a local OpenAI-compatible server such as Ollama, Xinference or GPUStack | Cloud key for a first run, local server when data must stay on the machine |

## Compatibility

- Windows 10 and Windows 11 x64 through Docker Desktop for Windows and WSL 2; Dify itself runs as Linux containers
- Docker Compose 2.35.0 or later is required by the 1.21.x environment files; older Compose versions may resolve service defaults differently
- macOS and Linux are officially documented as well, with 2 virtual CPUs and 8 GiB of VM memory recommended on Docker Desktop for Mac
- Community Edition license is a modified Apache 2.0: multi-tenant service use needs a commercial license, and the Dify logo and copyright in the console must stay in place
- Custom web deployments built from source need the new Vite workflow: pnpm -C web run build then pnpm -C web run start; Next.js and vinext launch scripts no longer apply
- Legacy KnowledgeFS compose profiles (knowledge-fs, knowledge-fs-celery, knowledge-fs-unstructured) were removed in 1.21.1; back up data before moving those services out of COMPOSE_PROFILES
- Bundled services in the default profile: PostgreSQL, Redis, Weaviate, nginx, api, worker, web, plugin daemon and a local agent sandbox; external databases and other vector stores can be substituted
- Cloud providers and local OpenAI-compatible servers (Ollama, Xinference, GPUStack, LocalAI) are both supported as model backends
- The API pins transformers 5.27.1 with a minimum of 5.25.0 in 1.21.1 for CVE-2026-145808 and CVE-2026-80047; hiredis 3.5.0 fixes a Redis memory leak in Celery workers

## FAQ

<details>
<summary>Is Dify free?</summary>

The Community Edition is free to download and run from the GitHub repository. It uses a modified Apache 2.0 license: you can use it commercially, including as a backend for your own applications, but operating a multi-tenant service with it needs a written commercial license from LangGenius, and you cannot remove the Dify logo or copyright from the console frontend. A paid cloud edition is also available at cloud.dify.ai, and the Marketplace has optional paid plugins.

</details>

<details>
<summary>Is there a native Windows installer?</summary>

No. Dify runs as a set of Linux containers and the official Windows path is Docker Desktop with the WSL 2 backend. Install Docker Desktop, keep the repository and volumes inside the WSL 2 Linux filesystem, and run the Compose commands from a WSL shell. A Windows-based Docker engine without WSL 2 is not what the docs describe.

</details>

<details>
<summary>How much RAM does it need?</summary>

The docs ask for at least 2 CPU cores and 4 GiB of RAM for the bundled stack. In practice Docker Desktop on Windows reserves memory for its VM, so 8 GiB assigned to the VM is a sensible floor if you also run models or browsers on the same machine. Model inference is the real memory consumer; a 7B model on Ollama needs its own 6 to 8 GiB on top.

</details>

<details>
<summary>Where do model calls go, local or cloud?</summary>

Either. You configure providers in Settings, and each LLM node picks a model from them. Cloud keys from OpenAI, Anthropic, Gemini, DeepSeek and others work out of the box. Local servers appear as OpenAI-compatible providers, so Ollama, Xinference, GPUStack or LocalAI can serve any node. You can mix both in one workflow.

</details>

<details>
<summary>Why do Ollama URLs fail inside Docker?</summary>

Inside a container, localhost is the container itself. On Docker Desktop for Windows the host is reachable at host.docker.internal, so set the Ollama base URL to http://host.docker.internal:11434 and make sure Ollama listens on an interface the VM can reach, not only 127.0.0.1.

</details>

<details>
<summary>What changed in 1.21.1 that affects upgrades?</summary>

Upgrade the workflow resume workers first and roll them back last, because Graphon 0.10.0 writes v4 pause checkpoints that 1.21.0 workers cannot read. Custom web deployments need the new Vite build and start commands. Legacy KnowledgeFS compose profiles were removed. OpenAPI streams for published apps omit some inputs, outputs and token usage, and unpublished apps return 409.

</details>

<details>
<summary>What is Point and Talk?</summary>

A canvas editing mode added in 1.21.1. Select the sparkles icon in a Workflow or Chatflow, click a node or empty canvas, and type or dictate a change such as rewriting a prompt or connecting two steps. Dify applies the edit to the draft and each change can be undone. Admins can hide the feature by setting WORKFLOW_POINT_AND_TALK_ENABLED to false.

</details>

<details>
<summary>Can I connect Claude Code or Codex to my workspace?</summary>

Yes, through a beta plugin shipped with 1.21.1. It installs difyctl locally, signs you in through the browser and lets the coding assistant propose a Workflow or Chatflow. You review and test the draft before approving publication. The connector setup is documented in the repository under connectors/agent-plugin.

</details>

<details>
<summary>How do I back up and restore?</summary>

Back up the .env file, the docker/volumes directory (PostgreSQL, Redis and Weaviate data) and any uploaded files, or take a dump with pg_dump and re-import it. Stop the stack with docker compose down before copying volumes so the database is consistent. Test the restore on another machine before you rely on it.

</details>

<details>
<summary>Can I expose it to the internet?</summary>

Only after hardening. Replace the bundled credentials with the security template in docker/envs/security.env.example, configure HTTPS with your own certificate, set trusted proxy headers and client IP handling. The Docker README covers all three sections. For anything public, put it behind a reverse proxy you control.

</details>

<details>
<summary>Where can I download Dify 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Dify 2026 1.21.1 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: dify 2026 free download, dify 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cv/download_dify-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>


## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 Marek Novotny.
