<?php

$oax = new OaXpress();

/**
 *	Initializes theme settings.
 */
$oax->theming_init();		// Do each time this file loaded.

/**
 * Implements template_preprocess().
 */
function crescent_preprocess(&$variables, $hook) {
	// set variables
	$variables['oac_path'] = drupal_get_path('theme', 'crescent');
#	$variables['oa'] = drupal_get_profile() == 'openauto' ? new OpenAuto() : false;
	$variables['oax'] = drupal_get_profile() == 'openauto' && class_exists('OaXpress') ? new OaXpress() : false;
}

/**
 * Implements template_preprocess_html().
 */
function crescent_preprocess_html(&$variables) {
	$oax = new OaXpress();
	$oac_path = $variables['oac_path'];
	// refine description
	$variables['pp_description'] = $oax->g('vars:oa_description', null);
	// add stylesheets
	$_css = '#backhome{background-image:url(' . theme_get_setting('oa_logo_smart') . ');}';
	$_ops = array(
		'type' => 'inline',
		'group' => CSS_THEME,
	);
	drupal_add_css($_css, $_ops);
	if (drupal_is_front_page()) {
		$kv_css = '#keyvis .liner {background-image:url(' . theme_get_setting('oa_keyvis') . ');}';
		drupal_add_css($kv_css, $_ops);
	}
/*
	$styles[$oac_path . '/stylist.php'] = array(
		'type' => 'file',
	#	'preprocess' => false,
	);
	foreach ($styles as $data => $options) {
		drupal_add_css($data, $options);
	}
*/
	// add javascripts
	$scripts[$oac_path . '/scripts/crescent.js'] = array(
		'scope' => 'footer',
		'group' => JS_THEME,
	);
	foreach ($scripts as $data => $options) {
		drupal_add_js($data, $options);
	}
	// set body classes
	global $theme;
	$variables['classes_array'][] = $theme;		// acturely browsing, displayed theme name
	if ($theme != 'openaqua') {
		$variables['classes_array'][] = 'siden';		// sidebar
	} elseif (!drupal_is_front_page()) {
		$variables['classes_array'][] = 'siden';		// sidebar
	}
}

/**
 * Implements template_preprocess_page().
 */
function crescent_preprocess_page(&$variables) {
#	dpm(current_path());
#	var_dump(current_path());
	// caution when out of OpenAuto
	if (drupal_get_profile() != 'openauto') {
		drupal_set_message('Sorry, this theme works properly under the circumstance with effective <i>OpenAuto</i> profile.', 'warning');
	}

	$variables['oa_page_footer'] = null;

	// remove D core's main content whitch automatically created and uncontrollable in admin panel.
	if ($variables['is_front']) {
		drupal_set_title('');		// remove the Welcome title by core
		unset($variables['page']['content']['system_main']);
	}
}

/**
 * Implements template_preprocess_block().
 */
function crescent_preprocess_block(&$variables) {
#dpm($variables['block']);
	global $language;
	$oax = new OaXpress();
	$subject = $variables['block']->subject;
	$i18n_mode = isset($variables['block']->i18n_mode) ? $variables['block']->i18n_mode : 0;
	$module = $variables['block']->module;
	$delta = $variables['block']->delta;
	$region = $variables['block']->region;
	// set universally
	$variables['title_attributes_array']['class'][] = 'block-title';
	$variables['oa_tag'] = 'div';
	$variables['oa_doubler'] = (object) array(
		'type' => 0,
		'open' => null,
		'close' => null,
	);
	// translate title with original fallback
	if ($i18n_mode && $subject) {
		$name = "blocks:$module:$delta:title";
		$variables['block']->subject = $oax->g($name, $subject);
	}
	// set heading tag
	if (strpos($region, 'header') !== false) {
		$variables['oa_hh'] = 'div';
	} else {
		$variables['oa_hh'] = 'h2';
	}

	// set individuals
	$variables['oa_fine_id'] = $variables['block_html_id'];
	if (isset($variables['block']->oa_is_flow)) {
		if ($variables['block']->oa_is_flow) {
			$variables['classes_array'][] = 'flow-content';
		}
	}
	switch ($module) {
		case 'menu':
		case 'oanav':
			$variables['oa_tag'] = 'nav';
			$variables['oa_fine_id'] = $delta;
			break;
		case 'oavis':
			$variables['oa_fine_id'] = $delta;
			switch ($delta) {
				case 'keyvis':
					$variables['block']->subject = null;
					$variables['classes_array'][] = 'expander';
					break;
				case 'diver':
					$variables['oa_hh'] = 'a';
					$variables['title_attributes_array']['href'] = '#content';
					$variables['content'] = null;
#					$variables['block']->subject = null;
					$variables['oa_tag'] = 'nav';
					break;
				case 'magnifier':
					$variables['oa_tag'] = 'fieldset';
					$variables['oa_hh'] = 'legend';
					$variables['title_attributes_array']['accesskey'] = 9;
					$variables['classes_array'][] = 'switcher';
					break;
				case 'organizer':
					$variables['oa_tag'] = 'address';
					break;
			}
			break;
		case 'locale':
			if ($delta == 'language') {
				$variables['oa_fine_id'] = 'lingo';
				$variables['oa_doubler'] = $oax->doubler();
				$variables['block']->subject = sprintf('<span>%s</span>', $variables['block']->subject);
				$variables['title_attributes_array']['class'][] = 'cork';
			}
			$variables['content'] .= "\n";
			break;
		case 'search':
			if ($delta == 'form') {
				$variables['oa_fine_id'] = 'detector';
				$variables['block']->subject = sprintf('<span>%s</span>', $variables['block']->subject);
				$variables['title_attributes_array']['class'][] = 'cork';
			}
			$variables['content'] .= "\n";
			break;
		case 'views':
#			dsm($variables);
			if ($delta == 'urgency-block') {
				break;
			}
			$views_view = isset($variables['elements']['#views_contextual_links_info']['views_ui']['view']) ? $variables['elements']['#views_contextual_links_info']['views_ui']['view'] : null;
			if (is_object($views_view)) {
				$arc_page_path = $oax->vvpath($views_view);
				$arc_page_uri = $arc_page_path ? url($arc_page_path, array('language' => $language)) : $arc_page_path;
				if ($arc_page_uri) {
				#	$subject = $variables['elements']['#block']->subject;
					$variables['block']->subject = "<a href=\"$arc_page_uri\">$subject</a>";
				}
			}
			break;
		default:
			break;
	}
	switch ($delta) {
		case 'urgency-block':
			$variables['classes_array'][] = 'liner';
			$variables['classes_array'][] = 'panel';
			$variables['classes_array'][] = 'picto';
			$variables['classes_array'][] = 'warning';
			$variables['oa_fine_id'] = 'urgencies';
			$variables['classes_array'][] = 'liner';
			break;
	}
	switch ($region) {
		case 'expander':
			break;
	}
}

/**
 * Implements template_preprocess_node().
 */
function crescent_preprocess_node(&$variables) {
#print_r($variables['elements']['#block']->region);
	$oax = new OaXpress();
	if (!$oax->is_node()) {
//		$variables['am_node_header'] .= 'hoge';
		$variables['am_node_footer'] = null;
	}
}

/**
 * Implements template_preprocess_field().
 */
function crescent_preprocess_field(&$variables, $hook) {
	$oax = new OaXpress();
	$element = $variables['element'];
	$items = $variables['items'];
	$fine_name = str_replace('field_', '', $element['#field_name']);
	$vocs = taxonomy_vocabulary_get_names();
	$node_type = isset($element['#bundle']) ? $element['#bundle'] : null;

	switch ($element['#field_name']) {
		case 'body':
			if ($element['#view_mode'] == 'teaser') {
				foreach ($items as $index => $item) {
					$variables['items'][$index]['#markup'] = $oax->gisten($item['#markup']);
				}
				$variables['am_field_wrap'] = false;
				$variables['am_item_tag'] = 'p';
			}
			break;
		case 'field_visage':
		#	print_r($items);
			$style_format = 'background-image: url(%s);';
			$variables['am_field_wrap'] = false;
			$variables['am_item_tag'] = 'figure';
			if (($element['#view_mode'] == 'full' && isset($items[0]['#item']['is_default'])) || ($element['#view_mode'] == 'teaser' && !$oax->is_nailist())) {
				$variables['items'] = array();
			} elseif ($element['#view_mode'] == 'teaser') {
				$variables['item_attributes_array'][0]['style'] = sprintf($style_format, file_create_url($items[0]['#item']['uri']));
			}
			break;
	}

	// g11n of taxonomy field's label
	if (array_key_exists($fine_name, $vocs)) {
		$vid = $vocs[$fine_name]->vid;
		$variables['label'] = $oax->g("taxonomy:vocabulary:$vid:name", $variables['label']);
	}

	// adds class if primal
	if ($oax->is_primal($node_type, $element['#field_name'])) {
		$variables['classes_array'][] = 'primal';
	}
}

/**
 * Implements template_preprocess_views_view().
 */
function crescent_preprocess_views_view(&$variables) {
#dpm($variables);
	global $language;
	$oax = new OaXpress();
	$view = $variables['view'];
	$name = $variables['name'];

	if ($oax->is_nailist()) {
		$variables['classes_array'][] = 'nailsit';
	}

	if ($view->base_table == 'node') {
		$variables['classes_array'][] = 'runway';
	}

	if (isset($variables['more'])) {
		$title = $view->display['default']->display_options['title'];
		$more_text = $oax->g("views:$name:default:use_more_text", $title . '一覧');
		$arc_page_path = $oax->vvpath($view);
		$arc_page_uri = $arc_page_path ? url($arc_page_path, array('language' => $language)) : $arc_page_path;
		$variables['more'] = "<nav class=\"digger\"><a href=\"$arc_page_uri\">$more_text</a></nav>";
	}
}

/**
 * Implements template_preprocess_views_view_unformatted().
 */
function crescent_preprocess_views_view_unformatted(&$variables) {
	$view = $variables['view'];
#dsm($view);
	if ($view->base_table == 'node' && $view->current_display == 'block') {
		$variables['am_fields_wrap'] = true;
		$variables['am_fields_tag'] = 'article';
		$variables['am_fields_classes'][] = 'node';
	}
}

/**
 * Implements template_preprocess_views_view_fields().
 */
function crescent_preprocess_views_view_fields(&$variables) {
#dsm($variables['row']);
	$oax = new OaXpress();
	$view = $variables['view'];
	$row = $variables['row'];
	$fields = $variables['fields'];
	$id = $variables['id'];
	$node = node_load($row->nid);

	foreach ($fields as $fid => $field) {
		$bun = array(
			'tag' => 'div',
			'content' => $field->content,
			'attributes' => array(
				'class' => array(
					$field->class,
				),
			),
		);
		switch ($fid) {
			case 'title':
				$bun['tag'] = 'h3';
				if ($node->type == 'news') {
					if (isset($node->field_important[LANGUAGE_NONE][0]['value'])) {
						if ($node->field_important[LANGUAGE_NONE][0]['value']) {
							$path = drupal_get_path_alias('node/' . $node->nid);
							$title = $oax->sany($field->raw);
							$imp = '<span class="important">' . t('Important') . '</span> ';
							$bun['content'] = "<a href=\"$path\">$imp$title</a>";
						}
					}
				}
				break;
			case 'created':
				$bun['tag'] = 'time';
				$bun['attributes']['datetime'] = date('c', $field->raw);
				$bun['content'] = format_date($field->raw, 'oa_standard');
				break;
			case 'field_services':
		#		$bun = array();
#				$variables['fields'][$fid]->label_html = 'eii';
#				$variables['fields'][$fid]->label_html = $oax->g("views:{$view->name}:block:field:field_data_field_services:field_services:label", $field->raw);
				break;
		}
		if (strpos($fid, 'field_') === 0) {
			$f_base = str_replace('field_', '', $fid);
			switch ($f_base) {
				case 'important':
				#	dsm($field);
					break;
				case 'visage':
					$style_format = 'background-image: url(%s);';
					if (!empty($node->{$fid})) {
						$file_uri = file_create_url($node->{$fid}[LANGUAGE_NONE][0]['uri']);
					} else {
						$noimage = file_load(variable_get('oa_noimage', 1));
						$file_uri = file_create_url($noimage->uri);
					}
					$bun['attributes']['style'] = sprintf($style_format, $file_uri);
					$bun['tag'] = 'figure';
					break;
				default:
					$voc = taxonomy_vocabulary_machine_name_load($f_base);
					if (is_object($voc)) {
						$bun['tag'] = 'dd';
						$label = $oax->g("views:{$view->name}:block:field:field_data_field_services:field_services:label", $field->label);
						$variables['fields'][$fid]->wrapper_prefix = "<dl class=\"field primal\">\n";
						$variables['fields'][$fid]->wrapper_suffix = "</dl>\n";
						$variables['fields'][$fid]->label_html = "<dt>$label</dt>\n";
					}
					break;
			}
		}
		if (!empty($bun)) {
			$content = $oax->markup($bun);
			$variables['fields'][$fid]->content = $content;
		}
	}
#dpm($variables);
}

/**
 * Implements template_preprocess_search_result().
 */
function crescent_preprocess_search_result(&$variables) {
	// delete search helping informations.
	$variables['info'] = array();
}

/**
 * Implements template_process_page().
 */
function crescent_process_page(&$variables) {
	// delete welcome title on toppage
	if (drupal_is_front_page()) {
		$variables['title'] = null;
	}
}

/**
 * Implements template_process_block().
 */
function crescent_process_block(&$variables) {
}

/**
 * Implements template_process_node().
 */
function crescent_process_node(&$variables) {
}

/**
 * Implements template_process_views_view().
 */
function crescent_process_views_view(&$variables) {
}

/**
 * Implements template_process_views_view_fields().
 */
function crescent_process_views_view_fields(&$variables) {
#dpm($variables);
}

/**
 * Implements template_process_field().
 *
function crescent_process_field(&$variables, $hook) {
#var_dump(variable_get('oa_visage'));
#print_r($variables['element']);
}*/

/**
 * Implements THEME_links__locale_block().
 *
function crescent_links__locale_block($variables) {
	echo "<pre>\n";
	print_r($variables);
	echo "</pre>\n";
}*/

?>