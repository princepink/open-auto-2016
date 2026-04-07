<?php

/**
 * Implements hook_form_system_theme_settings_alter().
 */
function crescent_form_system_theme_settings_alter(&$form, &$form_state) {
#	var_dump(drupal_get_path('theme', $form_state['build_info']['args'][0]));
	// make common settings invisible
	$form['theme_settings'] = null;

	// set fields
	$form['openauto_exclusives'] = array(
		'#type' => 'markup',
		'#markup' => '<h2>OpenAuto 拡張設定</h2>',
	);
	$form['oa_edit_logo_smart'] = array(
		'#type' => 'fieldset',
		'#title' => 'スマホ用ロゴ設定',
		'#description' => 'スマートフォンなどで表示されるロゴを設定してください。',
	);
	$form['oa_edit_logo_smart']['oa_default_logo_smart'] = array(
		'#type' => 'checkbox',
		'#title' => 'デフォルトのスマホ用ロゴを使用',
		'#description' => 'このテーマが提供するロゴを使用します。',
		'#default_value' => theme_get_setting('oa_default_logo_smart'),
	);
	$form['oa_edit_logo_smart']['oa_logo_smart_extras'] = array(
		'#type' => 'container',
		'#attributes' => array(
			'style' => 'display: ' . (theme_get_setting('oa_default_logo_smart') ? 'none' : 'block') . ';',
		),
	);
	$form['oa_edit_logo_smart']['oa_logo_smart_extras']['oa_logo_smart_path'] = array(
		'#type' => 'textfield',
		'#title' => 'カスタムスマホ用ロゴへのパス',
		'#description' => '独自のスマホ用ロゴを使用する場合は、画像ファイルへのパスを入力してください。',
		'#element_validate' => array('_crescent_validator'),
		'#default_value' => str_replace('public://', '', theme_get_setting('oa_logo_smart_path')),
	);
	$form['oa_edit_logo_smart']['oa_logo_smart_extras']['oa_logo_smart_upload'] = array(
		'#type' => 'file',
		'#title' => 'スマホ用ロゴをアップロード',
		'#description' => 'サーバへのアクセス権限がない場合などは、こちらからアップロードすることもできます。',
		'#element_validate' => array('_crescent_validator'),
	);
	$form['oa_edit_keyvis'] = array(
		'#type' => 'fieldset',
		'#title' => 'キービジュアル設定',
		'#description' => 'キービジュアルを設定してください。',
	);
	$form['oa_edit_keyvis']['oa_default_keyvis'] = array(
		'#type' => 'checkbox',
		'#title' => 'デフォルトのキービジュアルを使用',
		'#description' => 'このテーマが提供するキービジュアルを使用します。',
		'#default_value' => theme_get_setting('oa_default_keyvis'),
	);
	$form['oa_edit_keyvis']['oa_keyvis_extras'] = array(
		'#type' => 'container',
		'#attributes' => array(
			'style' => 'display: ' . (theme_get_setting('oa_default_keyvis') ? 'none' : 'block') . ';',
		),
	);
	$form['oa_edit_keyvis']['oa_keyvis_extras']['oa_keyvis_path'] = array(
		'#type' => 'textfield',
		'#title' => 'オリジナルキービジュアルへのパス',
		'#description' => '独自のキービジュアルを使用する場合は、画像ファイルへのパスを入力してください。',
		'#element_validate' => array('_crescent_validator'),
		'#default_value' => str_replace('public://', '', theme_get_setting('oa_keyvis_path')),
	);
	$form['oa_edit_keyvis']['oa_keyvis_extras']['oa_keyvis_upload'] = array(
		'#type' => 'file',
		'#title' => 'キービジュアルをアップロード',
		'#description' => 'サーバへのアクセス権限がない場合などは、こちらからアップロードすることもできます。',
		'#element_validate' => array('_crescent_validator'),
	);

	// add hook to theme system submission
	$form['#submit'] = array('_crescent_submission');		// Describe this line: A form submitted by system_setting_form() wouldn't execute THISFUNC_submit() function automatically.
}

/**
 *	Validator
 */
function _crescent_validator($element, &$form_state, $form) {
	switch ($element['#name']) {
		case 'oa_logo_smart_path':
		case 'oa_keyvis_path':
			$file_path = DRUPAL_ROOT . '/' . $element['#value'];
			$exists = file_exists($file_path);
			if (!$exists) {
				$file_path = drupal_realpath(file_build_uri($element['#value']));
				$exists = file_exists($file_path);
			}
			if (!$exists) {
				$msg_format = '%sに指定のファイルがありません。';
				$msg_vals = array(
					'oa_logo_smart_path' => 'スマホ用ロゴ',
					'oa_keyvis_path' => 'キービジュアル',
				);
				form_error($element, sprintf($msg_format, $msg_vals[$element['#name']]));
			}
			break;
	}
}

/**
 *	Additional submission
 */
function _crescent_submission($form, &$form_state) {
	$oax = new OaXpress();
	global $base_url;
	$theme = $form_state['build_info']['args'][0];
	$theme_path = drupal_get_path('theme', $theme);

	// proceeds files uploading
	$defaults = $oax->theme_xtra_dfaults($theme);
	$dest_format = 'public://openauto/images/%s';
	$validators = array(
		'file_validate_is_image' => array(),
		'file_validate_extensions' => array('png gif jpg jpeg'),
	);
	foreach ($defaults as $handle => $_default) {
		switch ($handle) {
			case 'logo_smart':
				$dest_dir = 'logos';
				break;
			case 'keyvis':
				$dest_dir = 'keyvisuals';
				break;
			default:
				$dest_dir = null;
				break;
		}
		$destination = sprintf($dest_format, $dest_dir);

		$prefix = 'oa_';
		$uri_hand = $prefix . $handle;
		$def_hand = $prefix . 'default_' . $handle;
		$path_hand = $uri_hand . '_path';
		$fid_hand = $uri_hand . '_fid';
		$_up_hand = $uri_hand . '_upload';
		$default = file_create_url($_default);
	
		// check existing one
		$_fid = theme_get_setting($fid_hand);
		$x_file = $_fid ? file_load($_fid) : null;
	
		// temporal upload and validate
		$file = file_save_upload($_up_hand, $validators);
	
		// process valid / invalid
		if ($file) {
			// move to pub location
			$file = file_move($file, $destination, FILE_EXISTS_REPLACE);
			// set relational values
			$form_state['values'][$path_hand] = $file->uri;
			$form_state['values'][$uri_hand] = file_create_url($file->uri);
			$form_state['values'][$fid_hand] = $file->fid;
		}
		if ($form_state['values'][$def_hand]) {
			$form_state['values'][$uri_hand] = $default;
		}
	}
}
