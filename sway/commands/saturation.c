#include <stdlib.h>
#include <strings.h>
#include "sway/commands.h"
#include "sway/config.h"
#include "sway/output.h"
#include "sway/tree/container.h"

#define SATURATION_MAX 4.0f

static struct cmd_results *apply(struct sway_container *con) {
	output_configure_scene(NULL, &con->scene_tree->node, false, NULL);
	container_update(con);
	return cmd_results_new(CMD_SUCCESS, NULL);
}

static bool parse_value(const char *arg, float *out) {
	char *err;
	*out = strtof(arg, &err);
	return *err == '\0';
}

struct cmd_results *cmd_saturation(int argc, char **argv) {
	struct cmd_results *error = NULL;
	if ((error = checkarg(argc, "saturation", EXPECTED_AT_LEAST, 1))) {
		return error;
	}

	struct sway_container *con = config->handler_context.container;

	if (con == NULL) {
		return cmd_results_new(CMD_FAILURE, "No current container");
	}

	if (!strcasecmp(argv[0], "unset")) {
		con->saturation[0] = -1.0f;
		con->saturation[1] = -1.0f;
		con->saturation_degrees = 0.0f;
		return apply(con);
	}

	if (!strcasecmp(argv[0], "gradient")) {
		if (argc < 3 || argc > 4) {
			return cmd_results_new(CMD_INVALID,
					"Expected: gradient <from> <to> [degrees]");
		}
		float from, to, degrees = 0.0f;
		if (!parse_value(argv[1], &from) || !parse_value(argv[2], &to) ||
				(argc == 4 && !parse_value(argv[3], &degrees))) {
			return cmd_results_new(CMD_INVALID, "saturation float invalid");
		}
		if (from < 0 || from > SATURATION_MAX || to < 0 || to > SATURATION_MAX) {
			return cmd_results_new(CMD_FAILURE, "saturation value out of bounds");
		}
		con->saturation[0] = from;
		con->saturation[1] = to;
		con->saturation_degrees = degrees;
		return apply(con);
	}

	float current = con->saturation[0] >= 0 ?
		con->saturation[0] : config->default_saturation;

	float val;
	if (!parse_value(argc == 1 ? argv[0] : argv[1], &val)) {
		return cmd_results_new(CMD_INVALID, "saturation float invalid");
	}

	if (!strcasecmp(argv[0], "plus")) {
		val = current + val;
	} else if (!strcasecmp(argv[0], "minus")) {
		val = current - val;
	} else if (argc > 1 && strcasecmp(argv[0], "set")) {
		return cmd_results_new(CMD_INVALID,
				"Expected: set|plus|minus <0..4>, gradient <from> <to> [degrees], "
				"or unset: %s", argv[0]);
	}

	if (val < 0 || val > SATURATION_MAX) {
		return cmd_results_new(CMD_FAILURE, "saturation value out of bounds");
	}

	con->saturation[0] = val;
	con->saturation[1] = val;
	con->saturation_degrees = 0.0f;
	return apply(con);
}
