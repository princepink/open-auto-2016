<?php

/**
 * OaNod
 */
class OaNod extends OpenAuto {

	// Constances

	const PIN = 'oanod';		// programme identification name

	// Properties

	// Constructor

	public function __construct() {
		parent::__construct();
		$this->ini = $this->presets(self::PIN);
		$this->vocs = module_exists('oatax') ? $this->presets('oatax')['vocabularies'] : array();
		$this->noarcs = $this->_noarcs();
	}

	// Methods

	/**
	 *	Retuns node types who won't have an archive page.
	 */
	private function _noarcs() {
		$noarcs = array();
		$types = array_keys(node_type_get_types());
		foreach ($types as $type) {
			if (isset($this->ini[$type]['noarc']) && $this->ini[$type]['noarc']) {
				$noarcs[] = $type;
			}
		}
		return $noarcs;
	}

	/**
	 *	fired by a function in .install file of this module.
	 */
	public function inst() {
		// Assign fields to node types.
		$this->fielder();
	}

	/**
	 *	fired on profile setup process
	 */
	public function setupper() {
		$this->reservers();
		// Fire the external process to create i18n nodes.
		if (module_exists('oaglo')) {
			$oaglo = new OaGlo();
			$oaglo->nodes_globalizer();
		}
		// Fire the external process to create node navigations.
		if (module_exists('oanav')) {
			$oanav = new OaNav();
			$oanav->node_mlinks();
		}
	}

	/**
	 *	Returns all node types of project oriental.
	 */
	public function types() {
		$types = array();
		foreach ($this->ini['types'] as $_types) {
			$types = array_merge($types, $_types);
		}
		return $types;
	}

	/**
	 *	Checks if the $node_type is flow or not.
	 */
	public function is_flow($node_type) {
		$flows = $this->ini['types']['flows'];
		return in_array($node_type, $flows);
	}

	/**
	 *	Registers reserved node contents.
	 */
	public function reservers() {
		$live_types = node_type_get_types();		// An array of node types, as objects, keyed by the type.
		$_types = array_keys($live_types);
		$reservers = isset($this->ini['nodes']) ? $this->ini['nodes'] : array();
		$labels = $this->ini['labels']['_nodes'];
/*
		$defaults = array(
			'services' => 'misc',
			'administrations' => 'policies',
			'informations' => 'siteinfo',
		);
*/

#		$oanav = module_exists('oanav') ? new OaNav() : false;
#		$w8 = -40;
		foreach ($reservers as $nice => $type) {
			if (!in_array($type, $_types)) {
				continue;
			}
			$title = isset($labels[$nice]) ? $labels[$nice] : $this->ini['dummies']['node_title'][$this->lang_def] . " ($nice)";
			$args  = array(
				'type_nice' => $type,
				'node_nice' => $nice,
				'title' => $title,
				'lang' => $this->lang_def,
				'promote' => NODE_NOT_PROMOTED,
				'sticky' => NODE_NOT_STICKY,
		#		'fields' => array(),
			);
			if (isset($this->ini[$nice])) {
				$presets = $this->ini[$nice];
		#		$args += $this->ini[$nice];
			} else {
				$presets = array();
			}
			if (array_key_exists($type, $this->ini['primals'])) {
				if (isset($presets['fields'])) {
					$presets['fields'] += $this->ini['primals'][$type];
				} else {
					$presets['fields'] = $this->ini['primals'][$type];					
				}
			}
			$args += $presets;
			switch ($type) {
				case 'urgency':
					$args['sticky'] = NODE_STICKY;
					break;
				case 'news':
				case 'service':
				case 'formality':
				case 'administration':
					$args['promote'] = NODE_PROMOTED;
					break;
			}
			$node = $this->objectify($args);
			// Add body content
#			if ($type == 'general') {
				$node = $this->dum_builder($node);
#			}
			// Save the node.
			node_save($node);
		}
	}

	/**
	 *	Creates node object for registering.
	 *
	 *	@arg	$ld_nid	(int) node ID of the language default, for i18n.
	 */
	public function objectify($args, $ld_nid = 0) {
		$mn = $args['type_nice'];
		$nice = $args['node_nice'];
		$node = new stdClass();		// Create a new node object
		$node->type = $mn;		// Content type
		$node->language = $args['lang'];		// Or e.g. 'en' if locale is enabled
		node_object_prepare($node);		//Set some default values
		
		$node->title = $args['title'];
	#	$node->body[$node->language][0]['value'] = $complaint_body;
	#	$node->body[$node->language][0]['summary'] = text_summary($complaint_body);
	#	$node->body[$node->language][0]['format'] = 'full_html';
		$node->status = 1;		// (1 or 0): published or unpublished
		$node->promote = isset($args['promote']) ? $args['promote'] : 0;		// (1 or 0): promoted to front page or not
		$node->sticky = isset($args['sticky']) ? $args['sticky'] : 0;		// (1 or 0): sticky at top of lists or not
		$node->comment = 0;		// 2 = comments open, 1 = comments closed, 0 = comments hidden
		// Add author of the node.
		$node->uid = 1;
		// Set created date.
	#	$node->date = 'complaint_post_date';
	#	$node->created = strtotime('complaint_post_date');
		
	#	$path = 'content/mytest-' . date('YmdHis');
		$node->path = array('alias' => "$mn/$nice");
		if (isset($args['fields'])) {
			foreach ($args['fields'] as $key => $val) {
				$voc = taxonomy_vocabulary_machine_name_load($key);
				if (is_object($voc)) {
					$tid = $this->alias2id("$key/$val");
					if ($tid) {
						$node->{'field_' . $key}[LANGUAGE_NONE][]['tid'] = $tid;
					}
				} else {
					$node->{'field_' . $key}[LANGUAGE_NONE][]['value'] = $val;
				}
			}
		}

		// i18n process
		if (!empty($ld_nid)) {
			$node->tnid = $ld_nid;
		}
		return $node;
	}

	/**
	 *	Builds node body sample.
	 *	@note	i18n module set content data asin languga 'Undefined'.
	 */
	public function dum_builder(&$node) {
		$node->body['und'][0]['value'] = $this->ini['dummies']['body'][$node->language];
		$node->body['und'][0]['format'] = 'full_html';
		return $node;
	}

	/**
	 *	Builds fields for project node-types.
	 */
	public function fielder() {
		foreach ($this->_field_bases() as $field) {
			field_create_field($field);
		}
		foreach ($this->_field_instances() as $instance) {
			field_create_instance($instance);
		}
	}

	/**
	 *
	 */
	protected function _field_bases() {
		$field_bases = array();
		$fields = $this->ini['fields'];

		$tax_base = array(
			'type' => 'taxonomy_term_reference',
		);
		$tax_set = array(
			'allowed_values' => array(
				0 => array(
					'vocabulary' => null,
					'parent' => 0,		// required
				),
			),
			'options_list_callback' => 'i18n_taxonomy_allowed_values',
		);
		$bool_base = array(
			'type' => 'list_boolean',
		);
		$bool_set = array(
			'allowed_values' => array(
				0 => '',
				1 => '',
			),
#			'allowed_values_function' => '',
		);
		$image_base = array(
			'type' => 'image',
		);
		$image_set = array(
#			'default_image' => 16,
			'uri_scheme' => 'public',
		);

		// build project fields
		foreach ($fields as $field => $ftype) {
			$base = ${$ftype . '_base'};
			$field_name = "field_$field";
			$base['field_name'] = $field_name;		// must
			$base['cardinality'] = 1;
			$base['settings'] = ${$ftype . '_set'};
			$field_bases[$field_name] = $base;
		}

		// build taxonomy fields
		$cardinals = $this->presets('oatax')['cardinality'];
		foreach ($this->vocs as $voc) {
			$field_name = "field_$voc";
			$base = $tax_base;		// initialize
			$base['field_name'] = $field_name;		// must
		#	$base['module'] = 'taxonomy';
			$base['cardinality'] = isset($cardinals[$voc]) ? $cardinals[$voc] : -1;		// -1 for no-limit
			$tax_set['allowed_values'][0]['vocabulary'] = $voc;
			$base['settings'] = $tax_set;
			$field_bases[$field_name] = $base;
		}
		return $field_bases;
	}
	
	/**
	 *
	 */
	protected function _field_instances() {
		$field_instances = array();
		$ini = $this->ini;
		$node_types = $this->types();
		$p_fields = $ini['fields'];
		$labels = $ini['labels']['_fields'];

		$tax_cards = $this->presets('oatax')['cardinality'];

		$inst_default = array(
			'entity_type' => 'node',
			'required' => 0,		// 0 | 1
			'default_value' => NULL,
			'description' => '',
		);
		$tax_disp = array(
			'default' => array(
				'label' => 'above',
			#	'module' => 'i18n_taxonomy',
			#	'settings' => array(),
				'type' => 'i18n_taxonomy_term_reference_link',
				'weight' => 1,
			),
			'teaser' => array(
				'label' => 'above',
			#	'module' => 'i18n_taxonomy',
			#	'settings' => array(),
				'type' => 'i18n_taxonomy_term_reference_link',
				'weight' => 1,
			),
		);
		$bool_disp = array(
			'default' => array(
				'label' => 'above',
			#	'module' => 'list',
			#	'settings' => array(),
				'type' => 'list_default',
				'weight' => 2,
			),
			'teaser' => array(
				'label' => 'above',
			#	'module' => 'list',
			#	'settings' => array(),
				'type' => 'list_default',
				'weight' => 2,
			),
		);
		$image_disp = array(
			'default' => array(
				'label' => 'hidden',
#				'module' => 'image',
				'settings' => array(
					'image_link' => '',
					'image_style' => 'large',
				),
				'type' => 'image',
				'weight' => 2,
			),
			'teaser' => array(
				'label' => 'hidden',
#				'module' => 'image',
				'settings' => array(
					'image_link' => '',
					'image_style' => 'medium',
				),
				'type' => 'image',
				'weight' => 2,
			),
		);

		foreach ($node_types as $node_type) {
			if (!isset($ini[$node_type]['fields'])) {
				continue;
			}
			$fields = $ini[$node_type]['fields'];

			foreach ($fields as $field) {
				$instance = $inst_default;		// initialize
				$field_name = "field_$field";
				$instance_name = "node-$node_type-$field_name";
				$instance['field_name'] = $field_name;
				$instance['bundle'] = $node_type;
				$widget = array();
				if (array_key_exists($field, $ini['primals'][$node_type])) {
					$instance['required'] = 1;
				}
				if (in_array($field, $this->vocs)) {
					$vocabulary = taxonomy_vocabulary_machine_name_load($field);
					$instance['label'] = $vocabulary->name;
					$instance['display'] = $tax_disp;
					if ($field == 'tags') {
						$widget['type'] = 'taxonomy_autocomplete';
						$widget['settings'] = array(
							'autocomplete_path' => 'taxonomy/autocomplete',
						);
					} elseif (isset($tax_cards[$field]) && $tax_cards[$field] == 1) {
						$widget['type'] = 'options_select';
					} else {
						$widget['type'] = 'options_buttons';
					}
				} elseif (array_key_exists($field, $p_fields)) {
					$op = $p_fields[$field];
					$instance['label'] = isset($labels[$field]) ? $labels[$field] : $field_name;
					if ($field == 'visage') {
			#			$this->_visage_default();
						$image_set = array(
							'alt_field' => 1,
							'default_image' => variable_get('oa_noimage', 0),
						#	'file_extensions' => 'png gif jpg jpeg',
							'file_directory' => 'visages',
							'max_filesize' => '5 MB',
							'max_resolution' => '1280x1280',
							'min_resolution' => '480x480',
							'title_field' => 0,
						);
					}
					if (isset(${$op . '_disp'})) {
						$instance['display'] = ${$op . '_disp'};
					}
					if (isset(${$op . '_set'})) {
						$instance['settings'] = ${$op . '_set'};
					}
					if ($field == 'important') {
						$widget['weight'] = -10;
					}
					switch ($op) {
						case 'image':
							$widget['type'] = 'image_image';
							break;
						case 'bool':
							$widget['type'] = 'options_onoff';
							$widget['settings'] = array(
								'display_label' => 1,
							);
							break;
					}
				}
				$instance['widget'] = $widget;
				$field_instances[$instance_name] = $instance;
			}
		}
		return $field_instances;
	}

//[EOC]
}
