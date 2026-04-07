<?php

/**
 * Implements hook_variable_info().
 */
function oabas_variable_info($options) {
	$oa = new OpenAuto();
	$basics = $oa->basis['settings']['basics'];
	$titles = $oa->basis['labels']['_settings'];
#	$descriptions = $oa->basis['descriptions']['_settings'];

	foreach ($basics as $basic) {
		$variable[$basic] = array(
			'type' => $basic == 'oa_description' ? 'text' : 'string',
			'title' => isset($titles[$basic]) ? $titles[$basic] : $basic,
		#	'default' => variable_get($basic, ''),
			'localize' => true,
			'group' => 'oa_basics',
		);
	}
	return $variable;
}

/**
 * Implements hook_variable_group_info().
 */
function oabas_variable_group_info() {
	$oa = new OpenAuto();
	$groups['oa_basics'] = array(
		'title' => $oa->basis['labels']['_settings']['basics'],
	#	'description' => t('Settings for each node type.'),
	#	'access' => 'administer nodes',
	#	'path' => 'admin/openauto/basic', 
	);
	return $groups;
}
