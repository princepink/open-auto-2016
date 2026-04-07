<?php

define('OA_DIR', __DIR__);

// initial theme for installation.
#define('OA_THEME', 'openaqua');

/**
 * Implements hook_profile_details().
 */
function openauto_profile_details() {
	// set default language in installing
	$details['language'] = 'ja';

	return $details;
}

function _openauto_dir() {
	return __DIR__;
}

function _openauto_setup_task() {
	if (module_exists('oabas')) {
		$oa = new OpenAuto();
		$oa->setupper();
	}
	if (module_exists('oanod')) {
		$oanod = new OaNod();
		$oanod->setupper();
#		_oanod_reservers();
#		_oanod_refines();
	}
	if (module_exists('oanav')) {
		$oanav = new OaNav();
		$oanav->setupper();
	}
	if (module_exists('oaglo')) {
		_oaglo_add_langs();
		_oaglo_refine_langs();
		_oaglo_set_negopro();
		if (module_exists('oatax')) {
			_oaglo_trans_taxes();
		}
		if (module_exists('oanod')) {
			_oaglo_trans_types();
			_oaglo_entrans_nodes();
		}
		if (module_exists('oanav')) {
			_oaglo_trans_navs();
		}
		$oaglo = new OaGlo();
		$oaglo->setupper();
	}
	if (module_exists('oavis')) {
		$oavis = new OaVis();
		$oavis->setupper();
	}
}

/**
 * Implements hook_block_info_alter().
 */
function openauto_block_info_alter(&$blocks, $theme, $code_blocks) {
	$oa = new OpenAuto();
	// fix D7 core bug
	// turn down the unresonable challenge by system help block to reach unavailable region.
	if (in_array($theme, $oa->basis['themes']['fronts'])) {
		$candy = isset($blocks['system']['help']['region']) ? $blocks['system']['help']['region'] : 0;
		$all_themes = list_themes();
		$theme_info = $all_themes[$theme]->info;
		$availables = $theme_info['regions'];
		// check candidate availability - if not, turn it down.
		if (!array_key_exists($candy, $availables)) {
			$blocks['system']['help']['region'] = 0;
		}
	}
}

/**
 * Implements hook_install_tasks().
 */
function openauto_install_tasks(&$install_state) {
	$name = 'Set up OpenAuto';
	if (isset($_GET['locale']) && $_GET['locale'] == 'ja') {
		$name = 'OpenAuto のセットアップ';
	}
	$tasks['openauto_setup'] = array(
		'display_name' => $name,
		'display' => TRUE,
		'type' => 'normal',
		'run' => INSTALL_TASK_RUN_IF_REACHED,
		'function' => '_openauto_setup_task',
	);
	return $tasks;
}

/**
 * Implements hook_install_tasks_alter().
 *
 * @memo
 * To use variable_set(), at least 1 condition needed, coz 
 * variable_set() can't access to DB at the very beginning of installation.
 */
function openauto_install_tasks_alter(&$tasks, $install_state) {
	// alter locale selection form
	$tasks['install_select_locale']['function'] = '_openauto_select_locale';

	// put default country Japan
	$lang = variable_get('language_default');
	if (is_object($lang)) {
		if ($lang->language == 'ja') {
			variable_set('site_default_country', 'JP');
			if (!empty($conf)) {
				var_dump($conf);
			}
		}
	}

	if ($install_state['completed_task'] == 'install_system_module') {
		variable_set('oa_installing', true);
	}

	if ($install_state['active_task'] == 'install_finished') {
		variable_del('oa_installing');
	}
}

/**
 *	Limits installation language to only Japanese.
 */
function _openauto_select_locale(&$install_state) {
	// Find all available locales.
	$profilename = $install_state['parameters']['profile'];
	$locales = install_find_locales($profilename);
	$install_state['locales'] += $locales;
	$install_state['parameters']['locale'] = 'ja';
}

/**
 * Implements hook_form_FORM_ID_alter().
 */
function openauto_form_install_configure_form_alter(&$form, &$form_state, $form_id) {
	$form['site_information']['site_name']['#default_value'] = 'OpenAuto';
}

/*
function openauto_form_install_select_locale_form_alter(&$form, &$form_state, $form_id) {
	$form['locale']['en']['#default_value'] = '';
	$form['locale']['en']['#disabled'] = true;
	$form['locale']['ja']['#default_value'] = 'ja';
}
*/

/**
 * Implements hook_appstore_stores_info().
 *
function openauto_apps_servers_info() {
	// Displays the OpenPublic Apps in the admin Apps page.
#	$op_dir_path = drupal_realpath(drupal_get_path('profile', 'openpublic'));
#	$info =  drupal_parse_info_file($op_dir_path . '/openpublic.info');
	return array(
		'openpublic' => array(
			'title' => 'OpenPublic',
			'description' => "Apps for the Openpublic distribution",
			'manifest' => 'http://appserver.openpublicapp.com/app/query/openpublic-stable',
			'profile' => 'openpublic',
#			'profile_version' => isset($info['version']) ? $info['version'] : '7.x-1.x-dev',
#			'server_name' => !empty($_SERVER['SERVER_NAME']) ? $_SERVER['SERVER_NAME'] : '',
#			'server_ip' => !empty($_SERVER['SERVER_ADDR']) ? $_SERVER['SERVER_ADDR'] : '',
			'profile_version' => '7.x-1.x-dev',
			'server_name' => '',
			'server_ip' => '',
		),
	);
}*/
?>