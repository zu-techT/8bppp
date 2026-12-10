import { useState } from 'react';
import {
  CheckCircle2,
  Cpu,
  FileCode2,
  FolderGit2,
  GitBranch,
  Layers,
  PackageCheck,
  ShieldCheck,
  Terminal,
  Copy,
  Check,
} from 'lucide-react';

const WORKFLOW_YAML = `name: Build UltimateEngine8BP (NDK .so + Android APK)

on:
  push:
    branches: [ "**" ]
  pull_request:
    branches: [ "**" ]
  workflow_dispatch:

jobs:
  build-android:
    name: Compile arm64-v8a NDK Shared Library & APK
    runs-on: ubuntu-latest

    steps:
      - name: Checkout Repository
        uses: actions/checkout@v4

      - name: Set up JDK 17
        uses: actions/setup-java@v4
        with:
          distribution: 'temurin'
          java-version: '17'

      - name: Install Android SDK Platform 30 & NDK 24.0.8215888
        run: |
          SDK_ROOT="\${ANDROID_HOME:-\$ANDROID_SDK_ROOT}"
          SDKMANAGER=\$(find "\$SDK_ROOT/cmdline-tools" -name sdkmanager | sort -V | tail -n 1)
          echo "Using sdkmanager: \$SDKMANAGER"
          yes | "\$SDKMANAGER" --sdk_root="\$SDK_ROOT" --licenses || true
          "\$SDKMANAGER" --sdk_root="\$SDK_ROOT" "platform-tools" "platforms;android-30" "build-tools;30.0.3" "ndk;24.0.8215888"

      - name: Normalize Scripts & Remove Stale local.properties
        run: |
          rm -f local.properties
          sed -i 's/\\r$//' gradlew
          chmod +x gradlew

      - name: Compile Standalone Native Library (ndk-build arm64-v8a)
        run: |
          SDK_ROOT="\${ANDROID_HOME:-\$ANDROID_SDK_ROOT}"
          NDK_BIN="\$SDK_ROOT/ndk/24.0.8215888/ndk-build"
          "\$NDK_BIN" \\
            NDK_PROJECT_PATH="\$GITHUB_WORKSPACE/app/src/main" \\
            NDK_LIBS_OUT="\$GITHUB_WORKSPACE/app/src/main/libs" \\
            NDK_OUT="\$GITHUB_WORKSPACE/app/src/main/obj" \\
            APP_BUILD_SCRIPT="\$GITHUB_WORKSPACE/app/src/main/jni/Android.mk" \\
            NDK_APPLICATION_MK="\$GITHUB_WORKSPACE/app/src/main/jni/Application.mk" \\
            -j2
          mkdir -p artifacts/so
          cp -v app/src/main/libs/arm64-v8a/*.so artifacts/so/
          if [ -f "app/src/main/libs/arm64-v8a/lib@R3_75.so" ]; then
            cp -v "app/src/main/libs/arm64-v8a/lib@R3_75.so" "artifacts/so/libsoimod.so"
          fi
          ls -lh artifacts/so/

      - name: Build Debug & Release APKs via Gradle
        run: |
          ./gradlew assembleDebug assembleRelease --no-daemon --stacktrace
          mkdir -p artifacts/apk
          find app/build/outputs/apk -name "*.apk" -exec cp -v {} artifacts/apk/ \\;
          ls -lh artifacts/apk/

      - name: Upload Native Shared Libraries (.so) Artifact
        uses: actions/upload-artifact@v4
        with:
          name: UltimateEngine8BP-arm64-v8a-SO
          path: artifacts/so/*.so
          if-no-files-found: error

      - name: Upload Compiled APKs Artifact
        uses: actions/upload-artifact@v4
        with:
          name: UltimateEngine8BP-APKs
          path: artifacts/apk/*.apk
          if-no-files-found: error`;

const CI_FIXES = [
  {
    title: 'Removed Windows local.properties & Added to .gitignore',
    file: 'local.properties / .gitignore',
    detail:
      'Deleted hardcoded C:\\Users\\Toshiba\\AppData\\Local\\Android\\Sdk path so Linux GitHub Actions resolves ANDROID_SDK_ROOT automatically.',
  },
  {
    title: 'Fixed In-Function #include <fstream> in JNI_OnLoad',
    file: 'app/src/main/jni/main.cpp',
    detail:
      'Removed #include <fstream> placed inside JNI_OnLoad() body (already included at top-level via includes.h) to prevent C++20 namespace scope errors.',
  },
  {
    title: 'Hardened Android.mk NDK Flags & Include Paths',
    file: 'app/src/main/jni/Android.mk',
    detail:
      'Removed -Werror from LOCAL_CPPFLAGS so Clang NDK 24 does not abort on non-fatal warnings, and added $(LOCAL_PATH) to LOCAL_C_INCLUDES.',
  },
  {
    title: 'Added mavenCentral() & Release APK Signing',
    file: 'build.gradle / app/build.gradle',
    detail:
      'Added mavenCentral() alongside google() and jcenter(), enabled signingConfigs.debug on release builds, and set useLegacyPackaging = true for JNI libs.',
  },
  {
    title: 'Normalized gradlew LF Line Endings & Permissions',
    file: 'gradlew',
    detail:
      'Converted CRLF to LF and set executable mode (+x) so Ubuntu runners execute ./gradlew without /bin/sh^M errors.',
  },
  {
    title: 'Dual Output GitHub Actions Workflow (.so + .apk)',
    file: '.github/workflows/build.yml',
    detail:
      'Compiles standalone arm64-v8a binaries (lib@R3_75.so & libsoimod.so) via ndk-build AND builds signed Debug/Release APKs via Gradle, uploading both as artifacts.',
  },
];

export default function App() {
  const [copied, setCopied] = useState(false);

  const copyYaml = () => {
    navigator.clipboard.writeText(WORKFLOW_YAML);
    setCopied(true);
    setTimeout(() => setCopied(false), 2000);
  };

  return (
    <div className="min-h-screen bg-zinc-950 text-zinc-100 p-6 md:p-10 font-sans">
      <div className="max-w-6xl mx-auto space-y-8">
        {/* Header Banner */}
        <header className="border border-zinc-800 bg-zinc-900/70 rounded-xl p-6 flex flex-col md:flex-row md:items-center md:justify-between gap-4">
          <div className="space-y-1.5">
            <div className="flex items-center gap-2.5 text-emerald-400 text-xs font-mono uppercase tracking-wider">
              <ShieldCheck className="w-4 h-4" />
              <span>Workspace Ready for GitHub Push & Actions Build</span>
            </div>
            <h1 className="text-2xl md:text-3xl font-bold tracking-tight text-white">
              UltimateEngine8BP — NDK &amp; Gradle CI/CD Workspace
            </h1>
            <p className="text-sm text-zinc-400 max-w-2xl">
              Your Google Drive archive (<code className="text-zinc-200">UltimateEngine8BP.zip</code>) has been extracted into the project root, audited for Linux NDK 24.0.8215888 compatibility, and configured with GitHub Actions (<code className="text-emerald-300">.github/workflows/build.yml</code>).
            </p>
          </div>

          <div className="flex flex-col sm:flex-row md:flex-col gap-2 shrink-0 text-xs font-mono">
            <div className="bg-zinc-950 border border-zinc-800 rounded-lg px-3.5 py-2 flex items-center gap-2">
              <Cpu className="w-4 h-4 text-violet-400" />
              <span>ABI: arm64-v8a | C++20</span>
            </div>
            <div className="bg-zinc-950 border border-zinc-800 rounded-lg px-3.5 py-2 flex items-center gap-2">
              <PackageCheck className="w-4 h-4 text-emerald-400" />
              <span>NDK: 24.0.8215888 | SDK 30</span>
            </div>
          </div>
        </header>

        {/* Quick 3-Step GitHub Push Guide */}
        <section className="grid grid-cols-1 md:grid-cols-3 gap-4">
          <div className="border border-zinc-800 bg-zinc-900/40 rounded-xl p-5 space-y-2">
            <div className="flex items-center justify-between">
              <span className="text-xs font-mono uppercase tracking-wider text-violet-400">Step 01</span>
              <FolderGit2 className="w-4 h-4 text-violet-400" />
            </div>
            <h2 className="text-base font-semibold text-white">Connect GitHub in Studio</h2>
            <p className="text-xs text-zinc-400 leading-relaxed">
              Click the GitHub icon in the top bar of AI Studio to connect or create your GitHub repository and push this workspace directly.
            </p>
          </div>

          <div className="border border-zinc-800 bg-zinc-900/40 rounded-xl p-5 space-y-2">
            <div className="flex items-center justify-between">
              <span className="text-xs font-mono uppercase tracking-wider text-amber-400">Step 02</span>
              <GitBranch className="w-4 h-4 text-amber-400" />
            </div>
            <h2 className="text-base font-semibold text-white">Automatic Actions Trigger</h2>
            <p className="text-xs text-zinc-400 leading-relaxed">
              On every push (or manual trigger in the GitHub <strong>Actions</strong> tab), Ubuntu runner installs NDK 24.0.8215888 &amp; SDK 30 and compiles both NDK &amp; Gradle targets.
            </p>
          </div>

          <div className="border border-zinc-800 bg-zinc-900/40 rounded-xl p-5 space-y-2">
            <div className="flex items-center justify-between">
              <span className="text-xs font-mono uppercase tracking-wider text-emerald-400">Step 03</span>
              <Layers className="w-4 h-4 text-emerald-400" />
            </div>
            <h2 className="text-base font-semibold text-white">Download Built Artifacts</h2>
            <p className="text-xs text-zinc-400 leading-relaxed">
              Download <code className="text-zinc-200">UltimateEngine8BP-arm64-v8a-SO</code> (<code className="text-emerald-300">lib@R3_75.so</code> + <code className="text-emerald-300">libsoimod.so</code>) and <code className="text-zinc-200">UltimateEngine8BP-APKs</code> from the workflow run summary.
            </p>
          </div>
        </section>

        {/* Main Grid: Fixes Applied + Workflow YAML */}
        <div className="grid grid-cols-1 lg:grid-cols-12 gap-6">
          {/* Left Column: Pre-Push Audit & Fixes */}
          <div className="lg:col-span-5 space-y-4">
            <div className="flex items-center gap-2 text-sm font-semibold text-zinc-200">
              <CheckCircle2 className="w-4 h-4 text-emerald-400" />
              <span>Linux CI &amp; NDK Build Fixes Applied</span>
            </div>

            <div className="space-y-3">
              {CI_FIXES.map((item) => (
                <div
                  key={item.title}
                  className="border border-zinc-800/90 bg-zinc-900/50 rounded-lg p-4 space-y-1.5"
                >
                  <div className="flex items-center justify-between gap-2">
                    <h3 className="text-sm font-medium text-white">{item.title}</h3>
                  </div>
                  <div className="text-[11px] font-mono text-violet-300">{item.file}</div>
                  <p className="text-xs text-zinc-400 leading-relaxed">{item.detail}</p>
                </div>
              ))}
            </div>
          </div>

          {/* Right Column: .github/workflows/build.yml Viewer */}
          <div className="lg:col-span-7 flex flex-col space-y-4">
            <div className="flex items-center justify-between">
              <div className="flex items-center gap-2 text-sm font-semibold text-zinc-200">
                <FileCode2 className="w-4 h-4 text-violet-400" />
                <span>.github/workflows/build.yml</span>
              </div>
              <button
                onClick={copyYaml}
                className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-lg text-xs font-mono bg-zinc-800 hover:bg-zinc-700 text-zinc-200 transition-colors cursor-pointer"
              >
                {copied ? (
                  <>
                    <Check className="w-3.5 h-3.5 text-emerald-400" />
                    <span>Copied</span>
                  </>
                ) : (
                  <>
                    <Copy className="w-3.5 h-3.5" />
                    <span>Copy Workflow</span>
                  </>
                )}
              </button>
            </div>

            <div className="border border-zinc-800 bg-zinc-900/80 rounded-xl overflow-hidden flex-1 flex flex-col">
              <div className="border-b border-zinc-800 px-4 py-2.5 bg-zinc-950/60 flex items-center justify-between text-xs font-mono text-zinc-400">
                <div className="flex items-center gap-2">
                  <Terminal className="w-3.5 h-3.5 text-emerald-400" />
                  <span>GitHub Actions Runner: ubuntu-latest</span>
                </div>
                <span>Outputs: lib@R3_75.so, libsoimod.so, app-debug.apk, app-release.apk</span>
              </div>
              <pre className="p-4 text-xs font-mono text-zinc-300 overflow-x-auto leading-relaxed max-h-[540px] overflow-y-auto">
                <code>{WORKFLOW_YAML}</code>
              </pre>
            </div>
          </div>
        </div>
      </div>
    </div>
  );
}
