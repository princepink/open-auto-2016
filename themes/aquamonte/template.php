<?php

/**
 * Implements hook_html_head_alter().
 */
function aquamonte_html_head_alter(&$head_elements) {
#	var_dump($head_elements);
	// remove unsound Drupal head meta
	$kills = array(
		'system_meta_content_type',
	);
	foreach ($kills as $kill) {
		if (isset($head_elements[$kill])) {
			unset($head_elements[$kill]);
		}
	}
}

/**
 * Implements template_preprocess().
 */
function aquamonte_preprocess(&$variables, $hook) {
	$variables['am_path'] = drupal_get_path('theme', 'aquamonte');
#	$variables['oa'] = drupal_get_profile() == 'openauto' ? new OpenAuto() : false;
}

/**
 * Implements template_preprocess_html().
 */
function aquamonte_preprocess_html(&$variables) {
	$am_path = $variables['am_path'];
	// refine the title
	$titles = $variables['head_title_array'];
	$variables['head_title'] = $titles['name'];
	if (drupal_is_front_page()) {
		$variables['head_title'] .= empty($titles['slogan']) ? '' : ' - ' . $titles['slogan'];
	} else {
		$variables['head_title'] = empty($titles['title']) ? $titles['name'] : $titles['title'] . ' / ' . $titles['name'];
	}
	// set description
	$variables['pp_description'] = empty($titles['slogan']) ? null : $titles['slogan'];
	// add stylesheets
	$styles['https://maxcdn.bootstrapcdn.com/font-awesome/4.6.3/css/font-awesome.min.css'] = array(
		'type' => 'external',
	#	'group' => CSS_THEME,		// set no group or 0, to load earlier than theme styles
		'weight' => 0,
	);
	foreach ($styles as $data => $options) {
		drupal_add_css($data, $options);
	}
	// add javascripts
	$scripts['https://code.jquery.com/jquery-1.12.0.min.js'] = array(
		'scope' => 'footer',
		'type' => 'external',
		'group' => JS_THEME,
	);
	$scripts["window.jQuery || document.write('<script src=\"/distributors/h5bp/js/vendor/jquery-1.12.0.min.js\"><\\/script>')"] = array(
		'type' => 'inline',
		'scope' => 'footer',
		'group' => JS_THEME,
	);
	$scripts['https://code.jquery.com/ui/1.11.4/jquery-ui.min.js'] = array(
		'scope' => 'footer',
		'type' => 'external',
		'group' => JS_THEME,
	);
	$scripts[$am_path . '/distributors/h5bp/js/plugins.js'] = array(
		'scope' => 'footer',
		'group' => JS_THEME,
	);
	$scripts[$am_path . '/scripts/funk.js'] = array(
		'scope' => 'footer',
		'group' => JS_THEME,
	);
	foreach ($scripts as $data => $options) {
		drupal_add_js($data, $options);
	}
}

/**
 * Implements template_preprocess_page().
 */
function aquamonte_preprocess_page(&$variables) {
	// define logo
	global $base_url;
	$logo_width = 0;
	$logo_height = 48;
	$logo_uri = theme_get_setting('logo');
	$logo_path = str_replace($base_url, DRUPAL_ROOT, $logo_uri);
	if (file_exists($logo_path)) {
		$logo_sizes = getimagesize($logo_path);
		$logo_width = round($logo_height * $logo_sizes[0] / $logo_sizes[1]);
	}
	$variables['am_logo_width'] = $logo_width;
	$variables['am_logo_height'] = $logo_height;
	// define page heading
	if ($variables['is_front']) {
		$variables['am_hh'] = 'h1';
	} else {
		$variables['am_hh'] = 'div';
	}
	// define node or not
	if (isset($variables['node'])) {
		$variables['am_is_node'] = true;
	} else {
		$variables['am_is_node'] = false;
	}
	// define main#content attributes
	$main_attr = null;
	$main_attrs = array();
	if (!$variables['is_front'] && !isset($variables['node'])) {
		$main_attrs['class'][] = 'runway';
	}
	foreach ($main_attrs as $name => $values) {
		$value = is_array($values) ? implode(' ', $values) : $values;
		$main_attr .= " $name=\"$value\"";
	}
	$variables['am_main_content_attributes'] = $main_attr;
}

/**
 * Implements template_preprocess_region().
 */
function aquamonte_preprocess_region(&$variables) {
}

/**
 * Implements template_preprocess_block().
 */
function aquamonte_preprocess_block(&$variables) {
#	print_r($variables['content']);
}

/**
 * Implements template_preprocess_node().
 */
function aquamonte_preprocess_node(&$variables) {
	$is_full_page = $variables['page'] && !drupal_is_front_page();
	$variables['am_node_tag'] = $variables['page'] ? 'section' : 'article';
	$node_footer = $variables['display_submitted'] ? '<div class="submitted">' . $variables['submitted'] . '</div>' . "\n" : null;
	$node_title = $variables['title'];
	$node_uri = $variables['node_url'];
	// node header
	if ($is_full_page) {
		$node_header = "<header>\n";
		$node_title_format = '<h1 id="page-title" class="title">%s</h1>' . "\n";
		$node_header .= render($variables['title_prefix']);
		$node_header .= sprintf($node_title_format, $node_title);
		$node_header .= render($variables['title_suffix']);
		$node_header .= "</header>\n";
	} else {
		$node_header = "<h2><a href=\"$node_uri\">$node_title</a></h2>\n";
	}
	$variables['am_node_header'] = $node_header;
	// node footer
	if ($node_footer) {
		$variables['am_node_footer'] = $is_full_page ? "<footer>\n$node_footer</footer>\n" : $node_footer;
	} else {
		$variables['am_node_footer'] = null;
	}
}

/**
 * Implements template_preprocess_field().
 */
function aquamonte_preprocess_field(&$variables, $hook) {
	$variables['am_field_tag'] = 'dl';
	$variables['am_label_tag'] = 'dt';
	$variables['am_items_tag'] = 'div';
	$variables['am_item_tag'] = 'dd';
	$variables['am_field_wrap'] = true;
	$variables['am_items_wrap'] = false;

	switch ($variables['element']['#field_name']) {
		case 'body':
			$variables['am_field_wrap'] = false;
			$variables['am_item_tag'] = 'section';
			break;
	}
}

/**
 * Implements template_preprocess_taxonomy_term().
 */
function aquamonte_preprocess_taxonomy_term(&$variables) {
#print_r($variables['content']);
}

/**
 * Implements template_preprocess_views_view().
 */
function aquamonte_preprocess_views_view(&$variables) {
}

/**
 * Implements template_preprocess_views_view_unformatted().
 */
function aquamonte_preprocess_views_view_unformatted(&$variables) {
	$variables['am_fields_wrap'] = false;
	$variables['am_attributes'] = '';
	$variables['am_fields_tag'] = 'section';
}

/**
 * Implements template_preprocess_FORM_ID().
 */
function aquamonte_preprocess_search_block_form(&$variables) {
}

/**
 * Implements template_process_page().
 */
function aquamonte_process_page(&$variables) {
	$variables['am_page_header'] = null;
	$variables['am_page_footer'] = null;
	// define page header
	$title = $variables['title'];
	$is_node = $variables['am_is_node'];
	if ($title && !$is_node) {		// Node title header processed by node.tpl.
		$page_header = "<header>\n";
		$page_title_format = '<h1 id="page-title" class="title">%s</h1>' . "\n";
		$page_header .= render($variables['title_prefix']);
		$page_header .= sprintf($page_title_format, $title);
		$page_header .= render($variables['title_suffix']);
		$page_header .= "</header>\n";
		$variables['am_page_header'] = $page_header;
	}
}

/**
 * Implements theme_textfield().
 */
function aquamonte_textfield($variables) {
	// make html5 input types available
	$fielders = array(
		'text', 
		'search', 
		'tel', 
		'url', 
		'email', 
		'password', 
		'datetime', 
		'month', 
		'week', 
		'time', 
		'datetime-local', 
		'number',
	);
	$type = 'text';
	$element = $variables['element'];
	$_type = isset($element['#attributes']['type']) ? $element['#attributes']['type'] : null;
	if ($_type) {
		if (is_string($_type)) {
			$candy = $_type;
		} elseif (is_array($_type)) {
			$candy = array_shift($_type);
		}
		if (isset($candy) && in_array($candy, $fielders)) {
			$type = $candy;
		}
	}
	$element['#attributes']['type'] = $type;
	element_set_attributes($element, array('id', 'name', 'value', 'size', 'maxlength'));
	_form_set_class($element, array('form-text'));
	
	$extra = '';
	if ($element['#autocomplete_path'] && !empty($element['#autocomplete_input'])) {
		drupal_add_library('system', 'drupal.autocomplete');
		$element['#attributes']['class'][] = 'form-autocomplete';
		
		$attributes = array();
		$attributes['type'] = 'hidden';
		$attributes['id'] = $element['#autocomplete_input']['#id'];
		$attributes['value'] = $element['#autocomplete_input']['#url_value'];
		$attributes['disabled'] = 'disabled';
		$attributes['class'][] = 'autocomplete';
		$extra = '<input' . drupal_attributes($attributes) . ' />';
	}
	
	$output = '<input' . drupal_attributes($element['#attributes']) . ' />';
	
	return $output . $extra;
}
?>