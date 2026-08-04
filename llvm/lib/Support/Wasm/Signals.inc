//===- Wasm/Signals.inc - Wasm Signal Handling ------------------*- C++ -*-===//
//
// WebAssembly delivers no signals. Every entry point here is a no-op or
// returns a benign default.
//
//===----------------------------------------------------------------------===//

void sys::unregisterHandlers() {}

void sys::CleanupOnSignal(uintptr_t Context) {}

void sys::RunInterruptHandlers() {}

void llvm::sys::SetInterruptFunction(void (*IF)()) {}

void llvm::sys::SetInfoSignalFunction(void (*Handler)()) {}

void llvm::sys::SetOneShotPipeSignalFunction(void (*Handler)()) {}

void llvm::sys::DefaultOneShotPipeSignalHandler() {}

bool llvm::sys::RemoveFileOnSignal(StringRef Filename, std::string *ErrMsg) {
  return false;
}

void llvm::sys::DontRemoveFileOnSignal(StringRef Filename) {}

void llvm::sys::AddSignalHandler(sys::SignalHandlerCallback FnPtr, void *Cookie,
                                 bool NeedsPOSIXUtilitySignalHandling) {}

void llvm::sys::PrintStackTrace(raw_ostream &OS, int Depth) {}

void llvm::sys::DisableSystemDialogsOnCrash() {}

void llvm::sys::PrintStackTraceOnErrorSignal(StringRef Argv0,
                                             bool DisableCrashReporting) {}
