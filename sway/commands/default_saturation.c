#include <string.h>
#include "sway/commands.h"
#include "sway/config.h"
#include "sway/output.h"
#include "sway/tree/arrange.h"
#include "sway/tree/root.h"

struct cmd_results *cmd_default_saturation(int argc, char **argv) {
	struct cmd_results *error = NULL;
	if ((error = checkarg(argc, "default_saturation", EXPECTED_EQUAL_TO, 1))) {
		return error;
	}

	char *err;
	float val = strtof(argv[0], &err);
	if (*err || val < 0.0f || val > 4.0f) {
		return cmd_results_new(CMD_INVALID, "default_saturation float invalid");
	}

	config->default_saturation = val;

	if (config->active) {
		// Every buffer that has no saturation of its own reads this, so the
		// whole scene has to be walked again; arranging does not do it.
		output_configure_scene(NULL, &root->root_scene->tree.node, false, NULL);
		arrange_root();
	}

	return cmd_results_new(CMD_SUCCESS, NULL);
}
