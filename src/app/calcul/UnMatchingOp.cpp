// APP
#include <app/calcul/UnMatchingOp.h>
#include <app/params/ThemeParameters.h>

// BOOST
#include <boost/progress.hpp>

// EPG
#include <epg/Context.h>
#include <epg/params/EpgParameters.h>
#include <epg/sql/tools/numFeatures.h>
#include <epg/sql/DataBaseManager.h>
#include <epg/tools/StringTools.h>
#include <epg/tools/TimeTools.h>
#include <epg/tools/FilterTools.h>
#include <ome2/feature/sql/NotDestroyedTools.h>


namespace app
{
	namespace calcul
	{
		///
		///
		///
		UnMatchingOp::UnMatchingOp(
			std::string countryCode,
			bool verbose
		) :
			_countryCode(countryCode),
			_verbose(verbose)
		{
			_init();
		}

		///
		///
		///
		UnMatchingOp::~UnMatchingOp()
		{

			// _shapeLogger->closeShape("ps_cutting_ls");
		}

		///
		///
		///
		void UnMatchingOp::Compute(
			std::string countryCode,
			bool verbose
		) {
			UnMatchingOp op(countryCode, verbose);
			op._compute();
		}

		///
		///
		///
		void UnMatchingOp::_init()
		{
			//--
			_logger = epg::log::EpgLoggerS::getInstance();
			_logger->log(epg::log::INFO, "[START] initialization: " + epg::tools::TimeTools::getTime());

			//--
			_shapeLogger = epg::log::ShapeLoggerS::getInstance();
			// _shapeLogger->addShape("ps_cutting_ls", epg::log::ShapeLogger::POLYGON);

			//--
			epg::Context *context = epg::ContextS::getInstance();

			// epg parameters
			epg::params::EpgParameters const& epgParams = context->getEpgParameters();
			std::string const idName = epgParams.getValue(ID).toString();
			std::string const geomName = epgParams.getValue(GEOM).toString();
			std::string const countryCodeName = epgParams.getValue(COUNTRY_CODE).toString();
			std::string const borderTableName = epgParams.getValue(TARGET_BOUNDARY_TABLE).toString();
			std::string const edgeTableName = context->getEpgParameters().getValue(EDGE_TABLE).toString();
			
			// app parameters
			params::ThemeParameters *themeParameters = params::ThemeParametersS::getInstance();
			std::string const listAttrSeparator = themeParameters->getValue(LIST_ATTR_SEPARATOR).toString();
			std::string const listAttrJsonName = themeParameters->getValue(LIST_ATTR_JSON).toString();
			std::string const listAttrWName = themeParameters->getValue(LIST_ATTR_W).toString();

			//--
			_fsEdgeW = context->getDataBaseManager().getFeatureStore(edgeTableName, idName, geomName);

			//--
			_attrMerger = new ome2::calcul::utils::AttributeMerger(
				listAttrWName,
				listAttrJsonName,
				countryCodeName,
				listAttrSeparator,
				"#"
			);

			//--
			_logger->log(epg::log::INFO, "[END] initialization: " + epg::tools::TimeTools::getTime());
		};

		///
		///
		///
		void UnMatchingOp::_compute() {
			//--
			epg::Context *context = epg::ContextS::getInstance();

			// epg parameters
			epg::params::EpgParameters const& epgParams = context->getEpgParameters();
			std::string const geomName = epgParams.getValue(GEOM).toString();
			std::string const countryCodeName = epgParams.getValue(COUNTRY_CODE).toString();

			// app parameters
			params::ThemeParameters *themeParameters = params::ThemeParametersS::getInstance();
			std::string natIdName = themeParameters->getValue(NAT_ID_NAME).toString();

			std::set<std::string> idEdg2delete;

			ign::feature::FeatureType featTypEdgW = _fsEdgeW->getFeatureType();
			std::vector<std::string> vAttrNames;
			featTypEdgW.getAttributeNames(vAttrNames);

			boost::progress_display display(_fsEdgeW->numFeatures(), std::cout, "[ UNMATCHING ]\n");

			ign::feature::FeatureIteratorPtr itEdgeW = _fsEdgeW->getFeatures(ign::feature::FeatureFilter());
			while (itEdgeW->hasNext()) 
			{
				++display;

				ign::feature::Feature fEdgW = itEdgeW->next();
				std::string countryCodeEdgW = fEdgW.getAttribute(countryCodeName).toString();

				//DEBUG
				std::string id = fEdgW.getId();
				_logger->log(epg::log::DEBUG, id);

				if (countryCodeEdgW.find("#") == std::string::npos)
				{
					idEdg2delete.insert(fEdgW.getId());
					continue;
				}

				std::map<std::string, ign::feature::Feature> mCountryFeat;
				_attrMerger->unMerge(fEdgW, mCountryFeat);

				mCountryFeat.erase(_countryCode);

				ign::feature::Feature mergedFeat = _attrMerger->merge(mCountryFeat);

				mergedFeat.setId(fEdgW.getId());
				_fsEdgeW->modifyFeature(mergedFeat);
			}	

			boost::progress_display display2(idEdg2delete.size(), std::cout, "[ DELETE COUNTRY BEFORE UP ]\n");
			for (std::set<std::string>::const_iterator sit = idEdg2delete.begin(); sit != idEdg2delete.end(); ++sit)
			{
				++display2;
				_fsEdgeW->deleteFeature(*sit);
			}

		}
	}
}