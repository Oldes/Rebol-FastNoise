//   ____  __   __        ______        __
//  / __ \/ /__/ /__ ___ /_  __/__ ____/ /
// / /_/ / / _  / -_|_-<_ / / / -_) __/ _ \
// \____/_/\_,_/\__/___(@)_/  \__/\__/_// /
//  ~~~ oldes.huhuman at gmail.com ~~~ /_/
//
// Project: Rebol/FastNoise extension
// SPDX-License-Identifier: MIT
// =============================================================================
// Entry points for the Rebol/FastNoise extension module.
//
//   REB_EXT defined ... standalone fastnoise-<os>-<arch>.rebx
//   REB_EXT absent .... compiled into the host
//
// One-time setup lives in Fastnoise_Init(), called from the generated
// `_init` command when the module body evaluates - not from the entry
// points, so that `Options: [delay]` can postpone it until the module is
// imported.
//
// The entry points themselves (RX_Init, RX_Quit, RX_Abi, RX_Call of the
// library build, OS_Init_Ext_Fastnoise of the embedded one) are generated
// into gen-fastnoise.c.
//

#include "gen-fastnoise.h"

// Symbol of the registered handle type. Declared in the generated header
// (from the spec's `c-header:`), defined here.
REBCNT Handle_FNNode = 0;


// Registers the FNNode handle type.
//
// Returns plain TRUE/FALSE, NOT an RXR_* code: RXR_FALSE is 3, which is
// truthy in C. The generated handler raises an error on FALSE, so the import fails.
int Fastnoise_Init(void) {
	REBHSP spec;

	// No path-accessible field, so get_path/set_path are left unset (NULL).
	CLEARS(&spec);
	spec.size  = sizeof(FNNode);
	spec.flags = HANDLE_REQUIRES_HOB_ON_FREE;
	spec.free  = FNNode_free;
	spec.mold  = FNNode_mold;
	Handle_FNNode = RL_REGISTER_HANDLE_SPEC(cb_cast("FNNode"), &spec, sizeof(spec));
	if (!IS_HANDLE_REGISTERED(Handle_FNNode)) return FALSE;
	return TRUE;
}